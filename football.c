/* football.c */
#include <stdio.h>

int main() {
    int score;

    while (1) { // Loop indefinitely
        printf("Enter the NFL score (Enter 1 to stop): ");
        
        // Check if the input is an integer
        if (scanf("%d", &score) != 1) {
            printf("Invalid input: Please enter a number.\n\n");
            // Clear the input buffer
            while (getchar() != '\n'); 
            continue; // Go back to the start of the loop
        }

        // Exit condition
        if (score == 1) {
            break;
        }

        // --- Input Validation ---
        // Check for negative scores or 0, which are not valid score totals
        if (score < 1) {
            printf("Invalid input: Score must be a positive number (or 1 to stop).\n\n");
            continue; // Go back to the start of the loop
        }
        // --- End Validation ---

        printf("Possible combinations of scoring plays if a team’s score is %d:\n", score);

        int td2, td1, td, fg, safety;

        // Loop through all possibilities for TD + 2pt (8 points)
        for (td2 = 0; td2 * 8 <= score; td2++) {
            int score_after_td2 = score - (td2 * 8);

            // Loop through all possibilities for TD + FG (7 points)
            for (td1 = 0; td1 * 7 <= score_after_td2; td1++) {
                int score_after_td1 = score_after_td2 - (td1 * 7);

                // Loop through all possibilities for TD (6 points)
                for (td = 0; td * 6 <= score_after_td1; td++) {
                    int score_after_td = score_after_td1 - (td * 6);

                    // Loop through all possibilities for FG (3 points)
                    for (fg = 0; fg * 3 <= score_after_td; fg++) {
                        int score_after_fg = score_after_td - (fg * 3);

                        // Check if the remaining score can be covered by Safeties (2 points)
                        if (score_after_fg % 2 == 0) {
                            safety = score_after_fg / 2;
                            printf("%d TD + 2pt, %d TD + FG, %d TD, %d 3pt FG, %d Safety\n",
                                   td2, td1, td, fg, safety);
                        }
                    }
                }
            }
        }
        printf("\n"); // Add a newline for better formatting between prompts
    }

    return 0;
}