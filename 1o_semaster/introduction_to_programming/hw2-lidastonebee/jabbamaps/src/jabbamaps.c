// File: jabbamaps.c 
// Author: Amaryllis Papoutsa 
// Description: This program read a map with the distances of all pairs of cities that we want to visit and it calculates the least cost

#include <stdio.h> // Header file for the functions: printf, fprintf, fscanf, fopen, fclose
#include <string.h> // Header file for the function: strcmp 
#include <limits.h> // Header file for the use of INT_MAX

#define MAX_CITIES 64  // Maximum number of cities
#define INF INT_MAX    // Infinite value (used for unreachable distances)

// Structure for the cities
typedef struct {
    char name[256];  // Name of the city
} City; // The name of our new type we want to create, a struct of array (one or even more) with characters

City cities[MAX_CITIES];  // Array to store cities
int distance[MAX_CITIES][MAX_CITIES];  // 2D array to store distances between cities
int last_city = 0;        // Number of cities (starts at 0)

// Function to find the index of a city in the array
int city_index(char *name) { // Pointer point to the fisrt character of the string rather than the whole array with the string
    for (int i = 0; i < last_city; i++) { // Run through all the cities
        if (strcmp(cities[i].name, name) == 0) { // Comparing string by string
            return i;  // Return the index of the city if found
        }
    }
    return -1;  // If city is not found, return -1
}

// Function to add a city to the array
int add_city(char *name) {
    if (last_city >= MAX_CITIES) {
        // If we've reached the maximum number of cities, return an error
        fprintf(stderr, "Error: Cannot add more cities. The limit of %d cities has been reached.\n", MAX_CITIES);
        return -1;
    }
    int index = city_index(name);  // Check if the city already exists
    if (index != -1) return index;  // If the city exists, return its index

    // If the city doesn't exist, add it to the cities array
    strcpy(cities[last_city].name, name); // Copy the second string to the first one
    return last_city++;  // Return the new index and increment the city count
}

// Function to calculate the best route using a greedy approach
// We want to find the best route and the tatalo cost
// That's why we use pointer to make all the changes in the variables that are situated in the main program
void find_best_route(int *route, int *total_cost) { 
    int visited[MAX_CITIES] = {0};  // Array to track which cities have been visited
    *total_cost = 0;  // Initialize the total cost to 0
    int current_city = 0;  // Start from the first city (index 0)
    visited[current_city] = 1;  // Mark the first city as visited
    route[0] = current_city;  // Add the first city to the route
    int counter = 1;  // Counter to track the number of cities visited

    // Find the route by visiting all cities
    while (counter < last_city) { // Until to reach (running through) all cities
        int min_cost = INF;  // Initialize the minimum cost to infinity
        int next_city = -1;  // Initially, no next city has been selected

        // Find the city with the minimum distance that hasn't been visited yet
        for (int i = 0; i < last_city; i++) {
            if (!visited[i] && distance[current_city][i] != -1 && distance[current_city][i] < min_cost) {
                min_cost = distance[current_city][i];  // Update the minimum cost
                next_city = i;  // Update the next city
            }
        }

        // Visit the new city
        visited[next_city] = 1;  // Mark the city as visited
        route[counter++] = next_city;  // Add the city to the route
        *total_cost += min_cost;  // Add the cost to the total cost
        current_city = next_city;  // Update the current city to the next city
    }
}

// Main function
int main(int argc, char **argv) {
    // Check if the correct number of arguments are passed (the file name is required)
    if (argc != 2) {
        fprintf(stderr, "Usage: ./jabbamaps <filename>\n");
        return 1;
    }

    // Open the file containing the map data
    FILE *map_file = fopen(argv[1], "r");
    if (!map_file) {
        // If the file cannot be opened, print an error
        fprintf(stderr, "Failed to open file: %s\n", argv[1]);
        return 1;
    }

    // Check if the file is empty
    if (fgetc(map_file) == EOF) {
        fprintf(stderr, "The file is empty\n");
        fclose(map_file);
        return 1;
    }
    rewind(map_file);  // Rewind the file pointer to the beginning

    // Initialize the distance matrix (all distances set to -1 indicating no connection)
    for (int i = 0; i < MAX_CITIES; i++) {
        for (int j = 0; j < MAX_CITIES; j++) {
            distance[i][j] = -1;  // -1 means there is no connection
        }
    }

    char name0[256], name1[256];  // Variables to store city names
    int dist;  // Variable to store the distance between cities

    // Read the data from the file and store the distances
    while (fscanf(map_file, "%255[^-]-%255[^:]: %d\n", name0, name1, &dist) == 3) {
        // Add the cities to the array if they don't exist already
        int city0_index = add_city(name0);
        int city1_index = add_city(name1);

        // Store the distance between the two cities (bi-directional connection)
        distance[city0_index][city1_index] = dist;
        distance[city1_index][city0_index] = dist;
    }

    fclose(map_file);  // Close the file after reading

    // Calculate the best route and total cost
    int route[MAX_CITIES];  // Array to store the route
    int total_cost = 0;  // Variable to store the total cost
    find_best_route(route, &total_cost);  // Calculate the best route using the greedy approach

    // Display the route and total cost
    printf("We will visit the cities in the following order:\n");
    for (int i = 0; i < last_city; i++) {
        printf("%s", cities[route[i]].name);  // Print the name of the city
        // The  format specifier "%s" in order to print the whole string 

        // If it's not the last city, print the distance to the next city
        if (i < last_city - 1) {
            int next_city = route[i + 1];  // The next city in the route
            int cost = distance[route[i]][next_city];  // The distance between the two cities
            printf(" -(%d)-> ", cost);  // Print the distance
        }
    }

    // Print the total cost of the route
    printf("\nTotal cost: %d\n", total_cost);

    return 0;
}
