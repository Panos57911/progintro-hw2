#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define constants for maximum number of cities and large distance value 
#define MAX_CITIES 64 // Maximum number of cities
#define INF 1e9 // A large value representing infinity (for unconnected cities)


// Define a structure to represent each city
typedef struct {
    char name[50]; // City Name
    int distances[MAX_CITIES]; // Array to store distances from this city to other cities
} City;

// Array to hold all cities
City cities[MAX_CITIES];
int cityCount = 0; // Counter to kepp track of the number of cities
int visited[MAX_CITIES]; // Array tp track whether a city has been visited during TSA

// Function to add a connection between two cities with a given distance
void addCity(char *city1, char *city2, int distance) {
    
    // Check if the distance exceeds the maximum allowed value
    if (distance > 2147483647L ){
        printf("Error: Distance exceeds the maximum allowed");
        return;
    }

    // Check if the maximum number of cities has been reached
    if (cityCount >= MAX_CITIES) {
        printf("Error: Maximum number of cities (%d) exceeded\n", MAX_CITIES);
        return;  // Skip adding new cities
    }

    // Initialize indices for both cities as -1 (not found)
    int index1 = -1, index2 = -1;

    // Search for the cities in the array
    for (int i = 0; i < cityCount; i++) {
        if (strcmp(cities[i].name, city1) == 0) index1 = i;
        if (strcmp(cities[i].name, city2) == 0) index2 = i;
    }

    // If the city1 does not exist, add it
    if (index1 == -1) {
        strcpy(cities[cityCount].name, city1); // Copy the city name to the array
        memset(cities[cityCount].distances, INF, sizeof(cities[cityCount].distances)); // Set initial distances to infinity
        index1 = cityCount++; // Increment city count and set the index
    }

    // If the city2 does not exist, add it
    if (index2 == -1) {
        strcpy(cities[cityCount].name, city2); // Copy the city name to the array
        memset(cities[cityCount].distances, INF, sizeof(cities[cityCount].distances)); // initial distances to infinity
        index2 = cityCount++; // Increment city count and set the index
    }

    // Set the distance between the two cities (since the graph is undirected)
    cities[index1].distances[index2] = distance;
    cities[index2].distances[index1] = distance; // Undirected graph means both directions are set
}

//Function to perform the Travelling Salesman Algorithm (TSA)
void tsa(int start) {
    int current = start, next, totalCost = 0;
    printf("We will visit the cities in the following order:\n");

    // Initialize all cities as univisited
    for (int i = 0; i < cityCount; i++) visited[i] = 0;
    visited[start] = 1; // Mark the starting city as visited

    // Loop through the cities to visit them, one city at a time
    for (int i = 0; i < cityCount - 1; i++) {  // Loop one less since we don't want to include return to start
        int minDist = INF;  // Start with an infinite distance
        next = -1;

        // Find the nearest unvisited city
        for (int j = 0; j < cityCount; j++) {
            if (!visited[j] && cities[current].distances[j] < minDist) {
                minDist = cities[current].distances[j]; // Update minimum distance
                next = j; // Set next city to the closest one
            }
        }

        // If no unvisited city is found, something went wrong
        if (next == -1) {
            printf("Error: No path found!\n");
            return;
        }

        // Print the current city and the distance to the next city
        printf("%s -( %d )-> ", cities[current].name, minDist);
        totalCost += minDist; // Add the distance to the total cost
        visited[next] = 1; // Mark the next city as visited
        current = next; // Move to the next city
    }

    // Print the name of the last city visited
    printf("%s\n", cities[current].name);
    // Print the total cost, excluding the return to the starting city
    printf("Total cost (excluding return to start): %d\n", totalCost);
}

int main(int argc, char **argv) {
    // Check if exactly one argument is passed (the file name)
    if (argc != 2) {
        printf("Usage: ./jabbamaps map.txt\n");
        return 1;
    }

    // Open the file containing the map data
    FILE *map = fopen(argv[1], "r");
    if (!map) {
        perror("Error opening file"); // If file can't be opened, print error
        return 1;
    }

    // Read the file line by line
    char line[256];
    while (fgets(line, sizeof(line), map)) {
        size_t len = strlen(line);
        if (line[len - 1] == '\n') line[len - 1] = '\0'; // Remove the newline character from the end of the line

        char city1[50], city2[50];
        int distance;
        // Parse the line into two cities and a distance
        if (sscanf(line, "%49[^-]-%49[^:]: %d", city1, city2, &distance) == 3) {
            addCity(city1, city2, distance); // Add the connection between cities to the data structure
        } else {
            // If the line doesn't match the expected format, print an error
            printf("Error parsing line: %s\n", line);
        }
    }

    // Close the map file
    fclose(map);

    // Call TSA function starting from the first city (index 0)
    tsa(0); // Start TSA from the first city

    return 0;
}
