# Building Occupancy Manager

**Year 4 · ELS4 Smart City · 2026**

This ROS 2 node estimates how many people are in a building by combining simulated door counts, badge readings and Wi-Fi device counts. Each source has a configurable confidence weight, so a less reliable estimate has less influence on the result.

[Counter logic](src/occupancy_counter.cpp) · [State diagram](docs/state_diagram.png) · [Class diagram](docs/class_diagram_simplified.png) · [Tests](test/domain_checks.hpp)

## Design

The [building model](src/building.cpp) keeps the occupancy rules separate from the [ROS 2 node](src/occupancy_manager.cpp). The State pattern handles changes in building status. The Observer pattern connects the manager to fire, security and event notifications.

The [configuration](config/occupancy_manager.yaml) sets capacity, sensor weights, evacuation rate and lockdown threshold.

## Run the nine checks without ROS 2

From this folder, use a C++17 compiler to test sensor fusion, state transitions and edge cases.

```bash
g++ -std=c++17 -Iinclude src/building.cpp src/occupancy_counter.cpp src/occupancy_state.cpp test/standalone_domain_checks.cpp -o domain_checks
./domain_checks
```

## Run with ROS 2

The complete simulation requires ROS 2 Lyrical and the external Smart City packages `smart_city_common` and `smart_city_interfaces`, including `SetCount.srv`. Place this folder under the workspace’s `src/` directory. From the workspace root, run

```bash
colcon build --packages-up-to occupancy_node
source install/setup.bash
colcon test --packages-select occupancy_node
colcon test-result --verbose
ros2 launch occupancy_node occupancy_manager.launch.py
```

[← All projects](../README.md) · [Jamie O’Connor](https://github.com/404JayNotFound)
