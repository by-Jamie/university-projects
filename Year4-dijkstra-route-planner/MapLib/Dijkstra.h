// Alternative to 'ifndef' guards
// Reference: https://learn.microsoft.com/en-us/cpp/preprocessor/once
#pragma once

#include "CollegeMap.h"

#include <iostream>
#include <string>


/*
* Dijkstra uses CollegeMap to calculate shortest routes without owning or deleting the map.
*/
class Dijkstra {



private:

    // Pointer to the existing CollegeMap
    const CollegeMap* map;

    int* distance;
    bool* processed_node;
    int* parent;            // Stores previous node

    // Information about the current calculation
    int number_of_nodes;
    int starting_node;
    bool valid_result;

    // Helper functions
    void release_arrays();
    bool valid_destination(int destination) const;
    void print_route(std::ostream& stream, int destination) const;

    Dijkstra(const Dijkstra& original);
    Dijkstra& operator=(const Dijkstra& original);



public:
    Dijkstra(const CollegeMap& college_map);
    ~Dijkstra();


    // Calculate shortest routes from starting node
    bool run(int start);

    // Check calculation results and access distances
    // Reference: https://en.cppreference.com/cpp/language/member_functions
    bool has_result() const;
    bool reachable(int destination) const;
    int get_distance(int destination) const;

    // Display calculated routes or save them to a file
    void display_results(std::ostream& stream) const;
    void display_destination(std::ostream& stream, int destination) const;
    bool save_results(const std::string& filename) const;
};