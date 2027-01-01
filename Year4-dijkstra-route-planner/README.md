# Dijkstra Route Planner

Choose a starting node on a nine-node map and the console app finds the shortest path to every other node. It prints each path and its total weight, then saves the results to `routes.txt`.

[Map data](MapDemo/MTU_Map.txt) · [Dijkstra implementation](MapLib/Dijkstra.cpp) · [Example output](MapDemo/examples/routes.txt) · [Tests](MapTests/test.cpp)

## How it works

[CollegeMap](MapLib/CollegeMap.cpp) owns the weighted adjacency matrix. The [route planner](MapLib/Dijkstra.h) reads that matrix by reference, so it can recalculate paths after an edge changes. The demo also checks that editing a copy leaves the original map intact.

For example, starting at node 4, the shortest route to node 0 is **4 → 5 → 6 → 7 → 0**. Its four edges sum to **21**.

## Run the demo

In Visual Studio, open [RoutePlanner.slnx](MapLib/RoutePlanner.slnx) with the v145 C++ toolset installed. Restore the NuGet package listed in [packages.config](MapTests/packages.config), select **x64** and set **MapDemo** as the startup project. Run from the `MapDemo` working directory so the app can read `MTU_Map.txt`.

Alternatively, from this project folder with GCC and a POSIX shell, run

```sh
mkdir -p build
g++ -std=c++20 -IMapLib MapLib/CollegeMap.cpp MapLib/Dijkstra.cpp MapDemo/MapDemo.cpp -o build/route-planner
(cd MapDemo && ../build/route-planner)
```

Enter a node from 0 to 8. Use **4** to reproduce the example above.

## Tests

The 32 GoogleTest cases cover loading, copying, invalid inputs, disconnected nodes, route changes and result export. Run **MapTests** in Test Explorer or use an installed GoogleTest library with GCC.

```sh
mkdir -p build
g++ -std=c++20 -IMapLib MapLib/CollegeMap.cpp MapLib/Dijkstra.cpp MapTests/test.cpp -lgtest_main -lgtest -pthread -o build/map-tests
(cd build && ./map-tests)
```

---

[← All projects](../README.md)
