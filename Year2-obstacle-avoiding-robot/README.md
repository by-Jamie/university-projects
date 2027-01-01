# Obstacle-avoiding robot

A Java control system for a LEGO EV3 robot using leJOS. Six behaviours compete for control of the motors, allowing the robot to interrupt normal movement when a sensor detects an obstacle.

[Behaviour arbitration](BehaviorRobot.java) · [Ultrasonic response](UltrasonicCollision.java) · [Bumper response](BumperCollision.java) · [Emergency stop](EmergencyStop.java)

## How the robot chooses an action

The leJOS arbitrator gives priority to the highest-ranked behaviour requesting control. For example, a bumper press takes precedence over ultrasonic avoidance, even when both sensors detect the same obstacle.

| Priority | Behaviour |
| --- | --- |
| 6 · Highest | [Emergency stop using the EV3 Enter button](EmergencyStop.java) |
| 5 | [Physical contact detected by the bumper](BumperCollision.java) |
| 4 | [Ultrasonic obstacle detection](UltrasonicCollision.java) |
| 3 | [Light response](LightBehavior.java) |
| 2 | [Sound response](SoundBehavior.java) |
| 1 · Default | [Forward movement](MoveForward.java) |

## Hardware

The drive motors use ports B and C. Port A rotates the sensor. The touch, light, ultrasonic and sound sensors use S1 through S4 respectively.

## Build

Use a JDK with the [leJOS EV3 API 0.9.1-beta](https://repo.maven.apache.org/maven2/com/github/bdeneuter/lejos-ev3-api/0.9.1-beta/) on the classpath. From this directory, adjust the JAR path and compile all seven files together.

```sh
mkdir -p build
javac -source 8 -target 8 -cp /path/to/lejos-ev3-api-0.9.1-beta.jar -d build *.java
```

The entry point is `BehaviorRobot`. The command produces Java 8 bytecode. Check the JVM version on the EV3 before deploying with leJOS.

---

[← All projects](../README.md) · [Jamie O'Connor](https://github.com/by-Jamie)
