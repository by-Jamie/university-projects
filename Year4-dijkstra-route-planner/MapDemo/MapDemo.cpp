#include <iostream>
#include "CollegeMap.h"
#include "Dijkstra.h"


int main()
{
    std::cout << "MTU ROUTE PLANNER\n";
    std::cout << "========================================\n\n";

    CollegeMap map("MTU_Map.txt");

    // Check; Map failed to load
    if (!map.is_loaded()) {
        std::cout << "Failed to load MTU_Map.txt\n";
        return 1;
    }

    std::cout << "ORIGINAL MAP\n";
    std::cout << "----------------------------------------\n";
    std::cout << map << '\n';

    std::cout << "COPYING AND ASSIGNMENT\n";
    std::cout << "----------------------------------------\n";


    CollegeMap copied(map);
    CollegeMap assigned;
    assigned = map;

    copied.set_node_weight(0, 1, 10);


    std::cout << "Copy changed independently: " << ((map.get_node_weight(0, 1) != copied.get_node_weight(0, 1)) ? "Yes" : "No") << '\n';
    std::cout << "Assignment created equal map: " << ((assigned == map) ? "Yes" : "No") << "\n\n";


    {
        Dijkstra routes(map);

        int starting_node;

        std::cout << "SHORTEST ROUTES\n";
        std::cout << "----------------------------------------\n";


        // Allow the user to choose a starting node
        std::cout << "Enter starting node (0 to " << map.get_node_count() - 1 << "): ";
        if (!(std::cin >> starting_node)) {
            std::cout << "Invalid input.\n";
            return 1;
        }


        // Run Dijkstra from the chosen node
        if (!routes.run(starting_node)) {
            std::cout << "Dijkstra failed.\n";
            return 1;
        }


        // Display and save the routes
        std::cout << '\n';
        routes.display_results(std::cout);

        if (routes.save_results("routes.txt")) {
            std::cout << "\nRoutes saved successfully to routes.txt\n";
        }
        else {
            std::cout << "\nFailed to save routes.\n";
        }


        std::cout << "\nWEIGHT CHANGE\n";
        std::cout << "----------------------------------------\n";


        if (!routes.run(0)) {
            std::cout << "Dijkstra failed.\n";
            return 1;
        }


        std::cout << "Before changing the weight:\n";
        routes.display_destination(std::cout, 1);


        // Change the node weight
        if (!map.set_node_weight(0, 1, 10)) {
            std::cout << "Failed to change node weight.\n";
            return 1;
        }


        // Recalculate routes after changing the weight
        if (!routes.run(0)) {
            std::cout << "Failed to recalculate shortest routes.\n";
            return 1;
        }


        // Display the updated route
        std::cout << "\nAfter changing the weight:\n";
        routes.display_destination(std::cout, 1);


        std::cout << "\nDIFFERENT STARTING NODE\n";
        std::cout << "----------------------------------------\n";


        // Run Dijkstra from a different starting node
        if (!routes.run(7)) {
            std::cout << "Failed to calculate routes from node 7.\n";
            return 1;
        }


        std::cout << "Route from node 7 to node 0:\n";
        routes.display_destination(std::cout, 0);
    }


    std::cout << "\nAGGREGATION\n";
    std::cout << "----------------------------------------\n";


    // Show that the map still exists after Dijkstra is destroyed
    std::cout << "Map still loaded: "
        << (map.is_loaded() ? "Yes" : "No") << '\n';


    std::cout << "Updated weight (0 -> 1): "
        << map.get_node_weight(0, 1) << '\n';

    return 0;
}