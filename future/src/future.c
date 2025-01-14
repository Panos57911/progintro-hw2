#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to calculate the average of the data within the window
double average(long long int window, double *data, long long int count) {
    double sum = 0.0;

    // Summing the values of the data
    for (long long int i = 0; i < count; i++) {
        sum += data[i];
    }

    // Return the average
    return sum / count;
}

int main(int argc, char **argv) {

    // Check if the number of arguments is valid (1 or 3 arguments: file name + optional window size)
    if (argc < 2 || argc > 4) {
        fprintf(stderr, "Usage: ./future <filename> [--window N (default: 50)]\n");
        return 1;
    }

    long long int window = 50;  // Default window size is 50

    // If a window size is provided as an argument, set it accordingly
    if (argc == 4) {
        if (strcmp(argv[2], "--window") != 0) {  // Check for the correct flag
            fprintf(stderr, "Error! Expected '--window' flag.\n");
            return 1;
        }
        window = atoll(argv[3]);  // Convert the window size argument to an integer
    }

    // Validate window size, it must be greater than 0
    if (window <= 0) {
        printf("Window too small!\n");
        return 1;
    }

    // Open the file containing the data
    FILE *data_file = fopen(argv[1], "r");
    if (!data_file) {
        perror("Failed to open file");
        return 1;
    }

    // Dynamically allocate memory to store the data for the window
    double *data = malloc(window * sizeof(double));
    if (!data) {
        fprintf(stderr, "Memory Allocation Failed!\n");
        fclose(data_file);
        return 1;
    }

    long long int count = 0;  // Variable to keep track of how many numbers have been read
    double value;

    // Read the file data and process each number
    while (fscanf(data_file, "%lf", &value) == 1) {
        if (count < window) {
            // Store the first `window` numbers in the data array
            data[count++] = value;
        } else {
            // Shift the window to make room for new data
            for (long long int i = 1; i < window; i++) {
                data[i - 1] = data[i];  // Move all elements to the left by 1
            }
            data[window - 1] = value;  // Add the new number at the end of the window

            // Calculate and print the average of the current window
            double avg = average(window, data, window);
            printf("Average: %.2lf\n", avg);
        }
    }

    fclose(data_file);  // Close the file after reading

    // If fewer data points are available than the window size, calculate the average for the available data
    if (count < window) {
        printf("Warning: Not enough data for the full window size. Calculating average for %lld data points.\n", count);
        double avg = average(window, data, count);  // Use count for smaller window size
        printf("Average: %.2lf\n", avg);
    }

    // Free the dynamically allocated memory
    free(data);

    return 0;
}
