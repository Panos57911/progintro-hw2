#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv){
    
    if(argc != 2){
        printf("Usage: ./jabbamaps map.txt\n");
        return 1;
    }

    FILE *map = fopen(argv[1],"r");
    char buffer[256];
    char city1[128], city2[128];
    long long int distance;
    if(!map){
        return 1;
    }
   while (fgets(buffer, sizeof(buffer), map) != NULL) {
        // Parse the line
        if (sscanf(buffer, "%[^-] - %[^:] : %lld", city1, city2, &distance) == 3) {
            // Trim trailing spaces from locations
            char *end;
            if ((end = strchr(city1, ' ')) != NULL) *end = '\0';
            if ((end = strchr(city2, ' ')) != NULL) *end = '\0';

            // Print or save locations
            printf("Location : '%s', Location 2: '%s', Distance: %lld\n", city1, city2, distance);
        } else {
            printf("Invalid line format: %s", buffer);
        }
    }

    // Close the file
    fclose(map);
     
    return 0;
}