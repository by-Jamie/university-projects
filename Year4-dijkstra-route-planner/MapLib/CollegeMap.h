// Alternative to 'ifndef' guards
// Reference https://learn.microsoft.com/en-us/cpp/preprocessor/once
#pragma once

#include <string>
#include <iostream>


/*
* CollegeMap stores the map information and manages its weight matrix
*/
class CollegeMap{


private:
    std::string map_name;
    int node_count;
	int* node_weights; // 2D array storing the weights between nodes

	// Helper functions
    void clear_node_weights();
    static void delete_matrix(int* matrix);
    static int* copy_matrix(const CollegeMap& original_map);



public:
    CollegeMap();
    CollegeMap(const std::string& filename);
    CollegeMap(const CollegeMap& original_map);
    CollegeMap& operator=(const CollegeMap& original_map);
    ~CollegeMap();


    // Trailing const prevent getters from modifying the obj
    // Reference: https://en.cppreference.com/cpp/language/member_functions
    bool load_map(const std::string& filename);
    std::string get_map_name() const;
    int get_node_count() const;
    int get_node_weight(int from, int to) const;
    bool set_node_weight(int from, int to, int weight);
    bool is_loaded() const;


    void display_map() const;


	// Overloaded operators; Comparing & Displaying maps
    bool operator==(const CollegeMap& original_map) const;
    bool operator!=(const CollegeMap& original_map) const;
    friend std::ostream& operator<<(std::ostream& stream, const CollegeMap& map);
};