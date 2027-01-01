#include "pch.h"
#include "CollegeMap.h"

#include <iomanip> // std::setw: https://en.cppreference.com/w/cpp/io/manip/setw
#include <fstream>
#include <iostream>
#include <climits>  //INT_MAX: https://en.cppreference.com/w/cpp/types/climits.html
#include <stdexcept>


CollegeMap::CollegeMap() : map_name(""), node_count(0), node_weights(0) {}

CollegeMap::CollegeMap(const std::string& filename) : map_name(""), node_count(0), node_weights(0) {
    load_map(filename);
}



// Release the dynamic allocated matrix
void CollegeMap::delete_matrix(int* matrix){
    delete[] matrix;
}



// Clear current map & release its memory
void CollegeMap::clear_node_weights()
{
    delete_matrix(node_weights);
    node_weights = 0;
    node_count = 0;
    map_name.clear();
}



// Create copy of another CollegeMaps matrix
int* CollegeMap::copy_matrix(const CollegeMap&original_map)
{
    if (!original_map.is_loaded()){
        return 0;
    }

    // Handling number of weights
    int total =original_map.node_count *original_map.node_count;
    int* result = new int[total];

    for (int i = 0; i < total; i++){
        result[i] =original_map.node_weights[i];
    }
    return result;
}



CollegeMap::CollegeMap(const CollegeMap&original_map) : map_name(original_map.map_name), node_count(0), node_weights(0){
    node_weights = copy_matrix(original_map);
    node_count =original_map.node_count;
}



CollegeMap& CollegeMap::operator=(const CollegeMap&original_map){
    
    //Check; self assignment
    if (this != &original_map){
        CollegeMap temp(original_map);


        // Swap map data with temp copy
		std::string old_name = map_name;
		map_name = temp.map_name;
        temp.map_name = old_name;

        int old_count = node_count;
        node_count = temp.node_count;
        temp.node_count = old_count;

        int* old_weights = node_weights;
        node_weights = temp.node_weights;
        temp.node_weights = old_weights;
    }

    return *this; // Return current object
}



// Destructor -> Release matrix & reset map data
CollegeMap::~CollegeMap(){
    clear_node_weights();
}



// Loadig and validating map
bool CollegeMap::load_map(const std::string& filename){
    
	// Check; empty filename
    if (filename.empty()){
        return false;
    }


    // Check; file open failure
    std::ifstream file(filename);
    if (!file){
        return false;
    }
    
    
    // Check; map name is empty or only whitespace
    // Reference:https://en.cppreference.com/w/cpp/language/escape
    std::string new_name;
    if (!std::getline(file, new_name) || new_name.find_first_not_of(" \t\r\n") == std::string::npos){
        return false;
    }


	// Check; node count is invalid
    int count = 0;
    if (!(file >> count) || count <= 0){
        return false;
    }


	// Check; large node count
    if (count > INT_MAX / count) {
        return false;
    }


    // Create new matrix to store weights
    int* new_weights = 0;

    try{
        new_weights = new int[count * count];


        // Read every weight from the file
        for (int i = 0; i < count; i++){
            for (int j = 0; j < count; j++){
                int weight_value = 0;


				// Check; weight value is invalid
                if (!(file >> weight_value) || weight_value < 0 || (i == j && weight_value != 0)){
                    delete_matrix(new_weights);
                    return false;
                }


				// Store the weight in the matrix
                new_weights[i * count + j] = weight_value;
            }
        }


        // Reject extra data after the matrix
        std::string extra_data;

        if (file >> extra_data){
            delete_matrix(new_weights);
            return false;
        }


		// Prepare the new map data for swapping with the current map
		// This prevents an invalid map from replacing the current valid map
        CollegeMap replacement;
        replacement.map_name = new_name;
        replacement.node_count = count;
        replacement.node_weights = new_weights;
        new_weights = 0;

		std::string previous_name = map_name;
		map_name = replacement.map_name;
		replacement.map_name = previous_name;

        int previous_count = node_count;
        node_count = replacement.node_count;
        replacement.node_count = previous_count;

        int* previous_weights = node_weights;
        node_weights = replacement.node_weights;
        replacement.node_weights = previous_weights;

        return true;
    }


    // Catch all 
    catch (...){
        delete_matrix(new_weights);
        return false;
    }
}



// Return map information without modifying it
// Trailing 'const' reference:https://en.cppreference.com/cpp/language/member_functions
std::string CollegeMap::get_map_name() const{
    return map_name;
}

int CollegeMap::get_node_count() const{
    return node_count;
}

bool CollegeMap::is_loaded() const{
    return node_weights != 0 && node_count > 0;
}



// Read the weight between two nodes
// Trailing 'const' reference:https://en.cppreference.com/cpp/language/member_functions
int CollegeMap::get_node_weight(int from, int to) const
{   
    // Check; map not loaded or node index out of range
    if (!is_loaded() || from < 0 || from >= node_count || to < 0 || to >= node_count){
        throw std::out_of_range("Node index out of valid range");
    }

    return node_weights[from * node_count + to];
}



// Change the weight between two nodes
bool CollegeMap::set_node_weight(int from, int to, int weight)
{   
	// Check; map not loaded, node index out of range, or invalid weight
    if (!is_loaded() || from < 0 || from >= node_count || to < 0 || to >= node_count || weight < 0 || (from == to && weight != 0)){
        return false;
    }

    node_weights[from * node_count + to] = weight;
    return true;
}



// Compare two maps
// Trailing 'const' reference:https://en.cppreference.com/cpp/language/member_functions
bool CollegeMap::operator==(const CollegeMap&original_map) const{
	// Check; map names and node counts are different
    if (map_name !=original_map.map_name || node_count !=original_map.node_count){
        return false;
    }

    int total = node_count * node_count;

    for (int i = 0; i < total; i++){
        if (node_weights[i] !=original_map.node_weights[i]){
            return false;
        }
    }

    return true;
}



bool CollegeMap::operator!=(const CollegeMap&original_map) const{
    return !(*this ==original_map);
}

// Display the map using the overloaded << operator

std::ostream& operator<<(std::ostream& stream, const CollegeMap& map)
{
    stream << "Map: " << map.map_name << '\n';
    stream << "Number of nodes: " << map.node_count << "\n\n";

    // Check; map not loaded
    if (!map.is_loaded()) {
        stream << "No map loaded.\n";
        return stream;
    }

    // Display column numbers
    stream << "      ";
    for (int j = 0; j < map.node_count; j++) {
        stream << std::setw(5) << j;
    }
    stream << '\n';

    stream << "      ";
    for (int j = 0; j < map.node_count; j++) {
		stream << "-----";
    }
    stream << '\n';

    // Display the weight matrix
    for (int i = 0; i < map.node_count; i++) {
        stream << std::setw(3) << i << " | ";

        for (int j = 0; j < map.node_count; j++) {
            stream << std::setw(5)
                << map.node_weights[i * map.node_count + j];
        }

        stream << '\n';
    }

    return stream;
}




// Display the map
void CollegeMap::display_map() const{
    std::cout << *this;
}
