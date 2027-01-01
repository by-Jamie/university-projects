import os
import argparse
import serial
import csv
from google.oauth2.credentials import Credentials
from google.auth.transport.requests import Request
from google_auth_oauthlib.flow import InstalledAppFlow
from googleapiclient.discovery import build
from googleapiclient.http import MediaFileUpload

# Constants
SCOPES = ['https://www.googleapis.com/auth/drive.file']     # This scope is required for Google Drive file access
CSV_FILENAME = 'sensor_data.csv'                            # Name of the CSV file where sensor data will be stored
SERIAL_PORT = None                                          # Serial port to communicate with the Arduino
BAUD_RATE = 9600                                            # Baud rate for the serial communication with the Arduino
CREDENTIALS_FILE = 'credentials.json'                       # Path to the Google credentials file


def authenticate_google_drive():
    """Authorise the logger and dashboard with the same desktop OAuth client."""
    creds = None
    if os.path.isfile("token.json"):
        creds = Credentials.from_authorized_user_file("token.json", SCOPES)
    if not creds or not creds.valid:
        if creds and creds.expired and creds.refresh_token:
            creds.refresh(Request())
        else:
            flow = InstalledAppFlow.from_client_secrets_file(CREDENTIALS_FILE, SCOPES)
            creds = flow.run_local_server(port=0)
        with open("token.json", "w", encoding="utf-8") as token:
            token.write(creds.to_json())
    return build("drive", "v3", credentials=creds)


def connect_to_arduino():
    """
    Attempts to establish a serial connection to the Arduino board using the specified port and baud rate.
    If the connection is successful, it returns the serial object to interact with Arduino.
    If it fails, an error message is printed, and the program exits.

    Returns:
        arduino (Serial): A serial object for communication with the Arduino.

    Raises:
        SerialException: If unable to open the specified serial port.
    """
    try:
        arduino = serial.Serial(SERIAL_PORT, BAUD_RATE)
        print("Connected to Arduino successfully!")
        return arduino
    except serial.SerialException as e:
        print(f"Error: Could not open port {SERIAL_PORT}. {e}")
        raise


def initialize_csv():
    """Write the header once, including when restarting an empty log."""
    if not os.path.exists(CSV_FILENAME) or not os.path.getsize(CSV_FILENAME):
        with open(CSV_FILENAME, "a", newline="", encoding="utf-8") as log:
            csv.writer(log).writerow(["Timestamp", "Light Level (%)", "Gas Concentration (MQ135)",
                                      "Humidity (%)", "Temperature (°C)"])


def upload_to_drive(service, csv_filename):
    """
    Uploads or updates the CSV file to Google Drive.
    It checks if the file already exists in the Google Drive. If it doesn't, it uploads the new file.
    If the file already exists, it updates the existing file with new data.

    Args:
        service (Resource): The authenticated Google Drive API service object.
        csv_filename (str): The name of the CSV file to upload or update.
    """
    # Metadata for the file being uploaded
    file_metadata = {'name': csv_filename}
    media = MediaFileUpload(csv_filename, mimetype='text/csv')  # Prepares the CSV file for upload

    # Checks if the file already exists on Google Drive to avoid duplicates
    query = f"name = '{csv_filename}' and trashed = false"
    results = service.files().list(q=query, fields="files(id, name)").execute()
    files = results.get('files', [])

    if not files:
        # Uploads file if it doesnt exist
        request = service.files().create(media_body=media, body=file_metadata, fields='id')
        file = request.execute()
        print(f"File uploaded successfully with ID: {file['id']}")
    else:
        # Updates the file if it exists
        file_id = files[0]['id']
        request = service.files().update(fileId=file_id, media_body=media).execute()
        print(f"File updated successfully with ID: {file_id}")


def main():
    """
    Main function to handle the process of data collection, logging, and uploading.
    This function:
        - Authenticates with the Google Drive and gets the service object
        - Connects to the Arduino
        - Initializes the CSV file for storing data
        - Continuously reads data from the Arduino and logs it to the CSV file
        - Uploads the CSV file to Google Drive after each data entry
    """

    service = authenticate_google_drive()
    arduino = connect_to_arduino()
    initialize_csv()

    try:
        # Loop for continuously collecting and logging data
        while True:
            data = arduino.readline().decode('utf-8').strip()
            print(f"Raw data received: '{data}'")

            # This will skip the 'bad data' (primarily sensor reading errors)
            if "Error" in data:
                print("Sensor error, skipping entry.")
                continue

            # Split the received data into separate values
            values = data.split(",")

            # This will check if the data is complete (all sensor values are present)
            if len(values) == 5:
                with open(CSV_FILENAME, mode='a', newline='', encoding='utf-8') as csv_file:
                    csv_writer = csv.writer(csv_file)
                    csv_writer.writerow(values)
                    csv_file.flush()                # Flush the buffer to write data immediately
                    print(f"Logged data: {values}")

                try:
                    # This will upload the updated CSV file to Google Drive
                    upload_to_drive(service, CSV_FILENAME)
                except Exception as error:
                    print(f"An error occurred during file upload: {error}")

    except KeyboardInterrupt:
        print("Data collection stopped by user.")

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Log Arduino readings to CSV and Google Drive.")
    parser.add_argument("--serial-port", required=True, help="Arduino port, e.g. COM4 or /dev/ttyACM0")
    SERIAL_PORT = parser.parse_args().serial_port
    main()
