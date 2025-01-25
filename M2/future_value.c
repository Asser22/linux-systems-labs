#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes for better structure
int parse_arguments(int argc, char *argv[], double *monthly_investment, double *annual_interest_rate, int *number_of_years);
void calculate_future_value(double monthly_investment, double annual_interest_rate, int number_of_years);
void display_usage(const char *program_name);

// Main entry point of the program
int main(int argc, char *argv[]) {
    double monthly_investment;
    double annual_interest_rate;
    int number_of_years;

    // Parse and validate input arguments
    if (parse_arguments(argc, argv, &monthly_investment, &annual_interest_rate, &number_of_years) != 0) {
        display_usage(argv[0]);
        return EXIT_FAILURE;
    }

    // Perform calculations and display the output
    calculate_future_value(monthly_investment, annual_interest_rate, number_of_years);

    return EXIT_SUCCESS; // Indicate successful completion
}

// Function to parse and validate command-line arguments
int parse_arguments(int argc, char *argv[], double *monthly_investment, double *annual_interest_rate, int *number_of_years) {
    if (argc != 4) { // Check if all 3 arguments are provided
        fprintf(stderr, "Error: Missing or invalid arguments.\n");
        return -1;
    }

    char *endptr;

    // Parse monthly investment
    *monthly_investment = strtod(argv[1], &endptr);
    if (*endptr != '\0' || *monthly_investment < 1 || *monthly_investment > 1000) {
        fprintf(stderr, "Error: Invalid input for monthly investment.\n");
        return -1;
    }

    // Parse annual interest rate
    *annual_interest_rate = strtod(argv[2], &endptr);
    if (*endptr != '\0' || *annual_interest_rate < 1 || *annual_interest_rate > 15) {
        fprintf(stderr, "Error: Invalid input for annual interest rate.\n");
        return -1;
    }

    // Parse number of years
    *number_of_years = strtol(argv[3], &endptr, 10);
    if (*endptr != '\0' || *number_of_years < 1 || *number_of_years > 50) {
        fprintf(stderr, "Error: Invalid input for number of years.\n");
        return -1;
    }

    return 0; // All arguments are valid
}

// Function to calculate future value and accumulated interest
void calculate_future_value(double monthly_investment, double annual_interest_rate, int number_of_years) {
    double monthly_interest_rate = annual_interest_rate / 12 / 100; // Convert annual interest rate to monthly
    double future_value = 0.0; // Total future value
    double accumulated_interest = 0.0; // Total accumulated interest

    // Print input details
    printf("\nMonthly Investment: %.2f\n", monthly_investment);
    printf("Yearly Interest Rate: %.2f%%\n", annual_interest_rate);
    printf("Years: %d\n\n", number_of_years);

    // Print table header
    printf("Year Accum Interest        Value\n");
    printf("==== ============== ============\n");

    // Loop through each year
    for (int year = 1; year <= number_of_years; ++year) {
        double year_interest = 0.0; // Interest for the current year

        // Loop through 12 months to calculate yearly totals
        for (int month = 0; month < 12; ++month) {
            future_value += monthly_investment; // Add monthly investment
            double monthly_interest = future_value * monthly_interest_rate; // Calculate monthly interest
            future_value += monthly_interest; // Add monthly interest to future value
            year_interest += monthly_interest; // Track the year's interest
        }

        accumulated_interest += year_interest; // Update total accumulated interest

        // Print results for the current year
        printf("%4d %14.2f %12.2f\n", year, accumulated_interest, future_value);
    }

    // Print the final future value
    printf("\nFuture value after %d years is $%.0f.\n", number_of_years, future_value);
}

// Function to display usage instructions
void display_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <monthly-investment> <annual-interest-rate> <number-of-years>\n\n", program_name);
    fprintf(stderr, "  monthly-investment: numeric value in range [1, 1000] representing the amount invested each month.\n");
    fprintf(stderr, "annual-interest-rate: decimal value in range [1, 15] representing the annual interest rate.\n");
    fprintf(stderr, "     number-of-years: integer value in range [1, 50] representing the duration of the investment in years.\n");
}
