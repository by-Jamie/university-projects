// Google Test syntax and fixture structure follow Appendix 4 of the assignment brief.

#include "pch.h"
#include "CollegeMap.h"
#include "Dijkstra.h"

#include <gtest/gtest.h>
#include <fstream>
#include <sstream>  // https://en.cppreference.com/w/cpp/header/sstream
#include <cstdio>
#include <stdexcept>
#include <string>


// Adapted from Appendix 4 of the assignment brief.
class MapTests : public ::testing::Test {
protected:
    const std::string map_file              =   "test_small_map.txt";
    const std::string disconnected_file     =   "test_disconnected_map.txt";
    const std::string one_node_file         =   "test_one_node_map.txt";
    const std::string bad_file              =   "test_bad_map.txt";
    const std::string saved_file            =   "test_saved_routes.txt";

    void SetUp() override {
        std::ofstream map_stream(map_file.c_str());
        map_stream << "Small_Map\n3\n"
            << "0 5 0\n"
            << "5 0 2\n"
            << "0 2 0\n";
        map_stream.close();

        std::ofstream disconnected_stream(disconnected_file.c_str());
        disconnected_stream << "Disconnected_Map\n3\n"
            << "0 4 0\n"
            << "4 0 0\n"
            << "0 0 0\n";
        disconnected_stream.close();

        std::ofstream single_stream(one_node_file.c_str());
        single_stream << "Single_Map\n1\n0\n";
        single_stream.close();
    }

    void TearDown() override {
        std::remove(map_file.c_str());
        std::remove(disconnected_file.c_str());
        std::remove(one_node_file.c_str());
        std::remove(bad_file.c_str());
        std::remove(saved_file.c_str());
    }
};



/*
* =========== MAP CREATION AND LOADING TESTS =================
*/

// Test; Creating an empty map using the default constructor
TEST(CollegeMapBasicTests, DefaultConstructorEmptyMap) {
    CollegeMap map;
    EXPECT_FALSE(map.is_loaded());
    EXPECT_EQ(0, map.get_node_count());
    EXPECT_EQ("", map.get_map_name());
}

// Test; Creating a map with a missing file
TEST(CollegeMapBasicTests, MissingFileLeavesMapEmpty) {
    CollegeMap map("this_file_doesnt_exist.txt");
    EXPECT_FALSE(map.is_loaded());
    EXPECT_EQ(0, map.get_node_count());
}

// Test; Creating a map with a valid file
TEST_F(MapTests, LoadsValidMapAndMetadata) {
    CollegeMap map(map_file);
    ASSERT_TRUE(map.is_loaded());
    EXPECT_EQ("Small_Map", map.get_map_name());
    EXPECT_EQ(3, map.get_node_count());
    EXPECT_EQ(5, map.get_node_weight(0, 1));
    EXPECT_EQ(0, map.get_node_weight(0, 2));
}

// Test; Loading a valid map into an empty object
TEST_F(MapTests, LoadMapIntoEmptyObject) {
    CollegeMap map;
    ASSERT_TRUE(map.load_map(map_file));
    EXPECT_EQ(3, map.get_node_count());
}

// Test; Loading an invalid map does not replace a previously loaded map
TEST_F(MapTests, InvalidMapDoesntReplaceValidMap) {
    CollegeMap map(map_file);
    ASSERT_TRUE(map.is_loaded());
    std::ofstream bad(bad_file.c_str());
    bad << "Bad_Map\n3\n0 5 0\n5 0 -2\n0 2 0\n";
    bad.close();

    EXPECT_FALSE(map.load_map(bad_file));
    EXPECT_TRUE(map.is_loaded());
    EXPECT_EQ("Small_Map", map.get_map_name());
    EXPECT_EQ(5, map.get_node_weight(0, 1));
}

// Test; Loading a map with invalid data is rejected
TEST_F(MapTests, InvalidDataIsRejected) {
    CollegeMap map;
    std::ofstream bad(bad_file.c_str());
    bad << "Bad_Map\n2\n1 3\n3\n"; // Nonzero diagonal and missing value
    bad.close();
    EXPECT_FALSE(map.load_map(bad_file));
}

// Test; Loading a map with extra data after the weight matrix is rejected
TEST_F(MapTests, RejectsExtraDataAfterWeightMatrix) {
    CollegeMap map;
    std::ofstream bad(bad_file.c_str());
    bad << "Bad_Map\n1\n0\nunexpected\n";
    bad.close();
    EXPECT_FALSE(map.load_map(bad_file));
}

// Test; Loading a map with negative weights is rejected
TEST_F(MapTests, RejectsNegativeWeights) {
	CollegeMap map;
	std::ofstream bad(bad_file.c_str());
	bad << "Bad_Map\n2\n0 -1\n-1 0\n";
	bad.close();
	EXPECT_FALSE(map.load_map(bad_file));
}

// Test; Loading a map with an invalid node count is rejected
TEST_F(MapTests, RejectsInvalidNodeCount) {
	CollegeMap map;
	std::ofstream bad(bad_file.c_str());
	bad << "Bad_Map\n0\n"; // Invalid node count
	bad.close();
	EXPECT_FALSE(map.load_map(bad_file));
}

// Test; Loading a map with an incomplete weight matrix is rejected
TEST_F(MapTests, RejectINcompleteMatrix) {
	CollegeMap map;
	std::ofstream bad(bad_file.c_str());
	bad << "Bad_Map\n3\n0 1 2\n3 4\n"; // Incomplete matrix
	bad.close();
	EXPECT_FALSE(map.load_map(bad_file));
}

// Test; Loading a map with a non-zero diagonal is rejected
TEST_F(MapTests, RejectNonZeroDiagonal) {
	CollegeMap map;
	std::ofstream bad(bad_file.c_str());
	bad << "Bad_Map\n2\n1 2\n3 4\n"; // Non-zero diagonal
	bad.close();
	EXPECT_FALSE(map.load_map(bad_file));
}



/*
* =========== NODE WEIGHT TESTS =================
*/

// Test; Invalid indices and weights are rejected
TEST_F(MapTests, RejectedMapWithNegativeWeights) {
    CollegeMap map(map_file);
    ASSERT_TRUE(map.is_loaded());
    EXPECT_FALSE(map.set_node_weight(-1, 1, 3));
    EXPECT_FALSE(map.set_node_weight(0, 3, 3));
    EXPECT_FALSE(map.set_node_weight(0, 1, -4));
    EXPECT_FALSE(map.set_node_weight(1, 1, 3));
    EXPECT_EQ(5, map.get_node_weight(0, 1));
    EXPECT_THROW(map.get_node_weight(3, 0), std::out_of_range);
}

// Test; Changing the weight of one edge does not change the reverse edge
TEST_F(MapTests, ChangingOneWeightDoesNotChangeTheReverseEdge) {
    CollegeMap map(map_file);
    ASSERT_TRUE(map.set_node_weight(0, 1, 9));
    EXPECT_EQ(9, map.get_node_weight(0, 1));
    EXPECT_EQ(5, map.get_node_weight(1, 0));
}



/*
* =========== COPYING AND ASSIGNMENT TESTS =================
*/

// Test; Copy constructor creates independent copy of the map
TEST_F(MapTests, CopyConstructorMakesIndependentCopy) {
    CollegeMap original(map_file);
    CollegeMap copied(original);
    ASSERT_TRUE(copied.set_node_weight(0, 1, 9));
    EXPECT_EQ(5, original.get_node_weight(0, 1));
    EXPECT_NE(original, copied);
}

// Test; Assignment operator creates independent copy of the map
TEST_F(MapTests, AssignmentOpMakesIndependentCopy) {
    CollegeMap original(map_file);
    CollegeMap assigned;
    assigned = original;
    EXPECT_EQ(original, assigned);
    ASSERT_TRUE(assigned.set_node_weight(0, 1, 9));
    EXPECT_EQ(5, original.get_node_weight(0, 1));
    EXPECT_NE(original, assigned);
}

// Test; Self-assignment does not change the map data
TEST_F(MapTests, SelfAssignmentKeepsMapData) {
    CollegeMap map(map_file);
    map = map;
    EXPECT_TRUE(map.is_loaded());
    EXPECT_EQ(5, map.get_node_weight(0, 1));
}

// Test; Copying an empty map does not cause errors
TEST_F(MapTests, CopysEmptyMapSafely) {
	CollegeMap empty;
	CollegeMap copied(empty);
	EXPECT_FALSE(copied.is_loaded());
	EXPECT_EQ(0, copied.get_node_count());
}


/*
* =========== OPERATORS AND DISPLAY TESTS =================
*/

// Test; Stream operator displays map metadata
TEST_F(MapTests, StreamAndDisplayMapOutputMetadata) {
    CollegeMap map(map_file);
    std::ostringstream stream;
    stream << map;
    EXPECT_NE(std::string::npos, stream.str().find("Small_Map"));
    EXPECT_NE(std::string::npos, stream.str().find("Number of nodes: 3"));
    EXPECT_NE(std::string::npos, stream.str().find("5"));
    // This method writes directly to the console.
    EXPECT_NO_THROW(map.display_map());
}



/*
* =========== DIJKSTRA ROUTE TESTS =================
*/

// Test; Dijkstra calculates shortest route from a single node
TEST_F(MapTests, ShortestRouteSingleNode) {
    CollegeMap map(one_node_file);
    Dijkstra routes(map);
    ASSERT_TRUE(routes.run(0));
    EXPECT_TRUE(routes.has_result());
    EXPECT_TRUE(routes.reachable(0));
    EXPECT_EQ(0, routes.get_distance(0));
}

// Test; Dijkstra calculates shortest route through an intermediate node
TEST_F(MapTests, ShortestRouteIntermediateNode) {
    CollegeMap map(map_file);
    Dijkstra routes(map);
    ASSERT_TRUE(routes.run(0));
    // Worked by hand: 0->1 costs 5, then 1->2 costs 2.
    EXPECT_EQ(7, routes.get_distance(2));
    std::ostringstream stream;
    routes.display_destination(stream, 2);
    EXPECT_NE(std::string::npos, stream.str().find("0 -> 1 -> 2"));
}

// Test; Dijkstra calculates shortest route from different starting nodes
TEST_F(MapTests, ShortestRouteDiffStartingNode) {
    CollegeMap map(map_file);
    Dijkstra routes(map);
    ASSERT_TRUE(routes.run(2));
    std::ostringstream stream;
    routes.display_destination(stream, 0);

    EXPECT_NE(std::string::npos,
        stream.str().find("2 -> 1 -> 0"));
    EXPECT_EQ(2, routes.get_distance(1));
    EXPECT_EQ(7, routes.get_distance(0));
    ASSERT_TRUE(routes.run(1));
    EXPECT_EQ(5, routes.get_distance(0));
    EXPECT_EQ(2, routes.get_distance(2));
}

// Test; Dijkstra reports unreachable nodes and throws exceptions for distance
TEST_F(MapTests, UnreachableNodesReported) {
    CollegeMap map(disconnected_file);
    Dijkstra routes(map);
    ASSERT_TRUE(routes.run(0));
    EXPECT_FALSE(routes.reachable(2));
    EXPECT_THROW(routes.get_distance(2), std::runtime_error);
    std::ostringstream stream;
    routes.display_destination(stream, 2);
    EXPECT_NE(std::string::npos, stream.str().find("unreachable"));
}

// Test; Dijkstra reruns after a weight change using the updated map
TEST_F(MapTests, RerunningAfterWeightChangeUsesUpdatedMap) {
    CollegeMap map(map_file);
    Dijkstra routes(map);
    ASSERT_TRUE(routes.run(0));
    EXPECT_EQ(5, routes.get_distance(1));
    ASSERT_TRUE(map.set_node_weight(0, 1, 9));
    ASSERT_TRUE(routes.run(0));
    EXPECT_EQ(9, routes.get_distance(1));
}

// Test; Dijkstra reruns after a weight change and finds a shorter alternative route
TEST_F(MapTests, ShortestRouteUsesAlternativePath) {
	CollegeMap map(map_file);
	Dijkstra routes(map);
	ASSERT_TRUE(routes.run(0));
	EXPECT_EQ(7, routes.get_distance(2));
	ASSERT_TRUE(map.set_node_weight(0, 2, 6));
	ASSERT_TRUE(routes.run(0));
	EXPECT_EQ(6, routes.get_distance(2));
}

// Test; Dijkstra reruns after a weight change and finds a shorter direct route
TEST_F(MapTests, DirectedMapProducesDifferentDistances) {
	CollegeMap map(map_file);
	Dijkstra routes(map);
	ASSERT_TRUE(routes.run(0));
	EXPECT_EQ(7, routes.get_distance(2));
	ASSERT_TRUE(map.set_node_weight(0, 2, 3));
	ASSERT_TRUE(routes.run(0));
	EXPECT_EQ(3, routes.get_distance(2));
    ASSERT_TRUE(routes.run(2));
    EXPECT_EQ(7, routes.get_distance(0));

}

// Test; Routes display the correct starting node
TEST_F(MapTests, DisplaysCorrectStartingNode) {
    CollegeMap map(map_file);
    Dijkstra routes(map);

    ASSERT_TRUE(routes.run(2));

    std::ostringstream stream;
    routes.display_results(stream);

    EXPECT_NE(std::string::npos,
        stream.str().find("Routes from node 2"));

    EXPECT_NE(std::string::npos,
        stream.str().find("2 -> 1 -> 0"));
}



/*
* =========== DIJKSTRA ERROR HANDLING TESTS =================
*/

// Test; Dijkstra clears previous results when starting node is invalid
TEST_F(MapTests, InvalidStartClearsPreviousResults) {
    CollegeMap map(map_file);
    Dijkstra routes(map);
    ASSERT_TRUE(routes.run(0));
    EXPECT_FALSE(routes.run(3));
    EXPECT_FALSE(routes.has_result());
    EXPECT_FALSE(routes.reachable(1));
    EXPECT_THROW(routes.get_distance(1), std::out_of_range);
}

// Test; Dijkstra clears previous results when starting node is below zero
TEST_F(MapTests, INvalidStartingNodeBelowZero) {
	CollegeMap map(map_file);
	Dijkstra routes(map);
	ASSERT_TRUE(routes.run(0));
	EXPECT_FALSE(routes.run(-1));
	EXPECT_FALSE(routes.has_result());
	EXPECT_FALSE(routes.reachable(1));
	EXPECT_THROW(routes.get_distance(1), std::out_of_range);
}

// Test; Dijkstra clears previous results when destination is invalid
TEST_F(MapTests, RejectsINvalidDestination) {
	CollegeMap map(map_file);
	Dijkstra routes(map);
	ASSERT_TRUE(routes.run(0));
	EXPECT_FALSE(routes.reachable(3));
	EXPECT_THROW(routes.get_distance(3), std::out_of_range);
	std::ostringstream stream;
	routes.display_destination(stream, 3);
	EXPECT_NE(std::string::npos, stream.str().find("Invalid destination"));
}

/*
* =========== FILE SAVING TESTS =================
*/

// Test; Dijkstra displays and saves results
TEST_F(MapTests, DisplayAndSaveResults) {
    CollegeMap map(map_file);
    Dijkstra routes(map);
    ASSERT_TRUE(routes.run(0));
    std::ostringstream stream;
    routes.display_results(stream);
    EXPECT_NE(std::string::npos,stream.str().find("0 -> 1 -> 2"));
    EXPECT_NE(std::string::npos, stream.str().find("Routes from node 0"));
    EXPECT_TRUE(routes.save_results(saved_file));
    std::ifstream saved(saved_file.c_str());
    ASSERT_TRUE(saved.good());
    std::string first_line;
    std::getline(saved, first_line);
    std::ostringstream saved_contents;
    saved_contents << saved.rdbuf();
    EXPECT_NE(std::string::npos,saved_contents.str().find("0 -> 1 -> 2"));
    EXPECT_EQ("Routes from node 0:", first_line);
}

// Test; Dijkstra cannot save results before running or with an empty filename
TEST_F(MapTests, CannotSaveBeforeRunningOrWithEmptyFilename) {
    CollegeMap map(map_file);
    Dijkstra routes(map);
    EXPECT_FALSE(routes.save_results(saved_file));
    ASSERT_TRUE(routes.run(0));
    EXPECT_FALSE(routes.save_results(""));
}



/*
* =========== AGGREGATION TESTS =================
*/

// Test; Destroying Dijkstra does not destroy the map
TEST_F(MapTests, DestroyingDijkstraDoesNotDestroyMap) {
    CollegeMap map(map_file);
    {
        Dijkstra routes(map);
        ASSERT_TRUE(routes.run(0));
    }
    EXPECT_TRUE(map.is_loaded());
    EXPECT_EQ(5, map.get_node_weight(0, 1));
}
