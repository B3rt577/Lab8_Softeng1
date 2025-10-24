/* temperature.c */
#include <stdio.h>
#include <ctype.h> // To use toupper()

int main() {
    double temp_in, temp_celsius, temp_out;
    char scale_in, scale_out;
    int valid_input = 1; // Flag to track input validity

    // 1. Get user input
    printf("Enter the temperature value: ");
    if (scanf("%lf", &temp_in) != 1) {
        printf("Error: Invalid temperature value. Please enter a number.\n");
        return 1; // Exit with an error
    }

    // Note the space before %c to consume the newline character from the previous scanf
    printf("Enter the original scale (C, F, or K): ");
    scanf(" %c", &scale_in);

    printf("Enter the scale to convert to (C, F, or K): ");
    scanf(" %c", &scale_out);

    // Make scale input case-insensitive
    scale_in = toupper(scale_in);
    scale_out = toupper(scale_out);

    // --- Input Validation ---
    
    // 2. Validate scales
    if (scale_in != 'C' && scale_in != 'F' && scale_in != 'K') {
        printf("Error: Invalid original scale '%c'. Must be C, F, or K.\n", scale_in);
        valid_input = 0;
    }
    if (scale_out != 'C' && scale_out != 'F' && scale_out != 'K') {
        printf("Error: Invalid target scale '%c'. Must be C, F, or K.\n", scale_out);
        valid_input = 0;
    }

    // 3. Validate for absolute zero
    if ( (scale_in == 'K' && temp_in < 0) ||
         (scale_in == 'C' && temp_in < -273.15) ||
         (scale_in == 'F' && temp_in < -459.67) ) {
        printf("Error: Temperature %.2f%c is below absolute zero.\n", temp_in, scale_in);
        valid_input = 0;
    }
    
    // If any validation failed, stop the program
    if (!valid_input) {
        return 1; // Exit with an error
    }
    // --- End Validation ---


    // 4. Convert the input temperature to Celsius (our base unit)
    switch (scale_in) {
        case 'C':
            temp_celsius = temp_in;
            break;
        case 'F':
            temp_celsius = (temp_in - 32) * 5.0 / 9.0;
            break;
        case 'K':
            temp_celsius = temp_in - 273.15;
            break;
        // No default case needed, as we validated 'scale_in' above
    }

    // 5. Convert from Celsius to the target scale
    switch (scale_out) {
        case 'C':
            temp_out = temp_celsius;
            break;
        case 'F':
            temp_out = (temp_celsius * 9.0 / 5.0) + 32;
            break;
        case 'K':
            temp_out = temp_celsius + 273.15;
            break;
        // No default case needed, as we validated 'scale_out' above
    }

    // 6. Display the converted temperature
    printf("Converted temperature: %.2f %c\n", temp_out, scale_out);

    // 7. Categorize and provide advisory based on the Celsius temperature
    //    Using 35.0 for Extreme Heat, as 20-35 range in prompt seems like a typo
    if (temp_celsius < 0) {
        printf("Temperature category: Freezing\n");
        printf("Weather advisory: Freezing cold! Bundle up.\n");
    } else if (temp_celsius < 10) {
        printf("Temperature category: Cold\n");
        printf("Weather advisory: It's cold. Wear a jacket.\n");
    } else if (temp_celsius < 25) {
        printf("Temperature category: Comfortable\n");
        printf("Weather advisory: Pleasant weather.\n");
    } else if (temp_celsius < 35) {
        printf("Temperature category: Hot\n");
        printf("Weather advisory: Drink lots of water!\n");
    } else {
        printf("Temperature category: Extreme Heat\n");
        printf("Weather advisory: Extreme heat! Stay indoors.\n");
    }

    return 0;
}