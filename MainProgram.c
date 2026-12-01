#include <stdio.h>
#define W 13 // width
#define MAX_COLS 20 // maximum limits of array
#define Spacing 18 // spacing of titles

int maximum;
int low[MAX_COLS];
int high[MAX_COLS];
int fvalues[MAX_COLS];
char text[MAX_COLS][32];
int cf = 0;

void tempo(){
    printf("%-*s", Spacing, ""); // temporary code (undeclared for now)
    for(int i = 0; i < 2; i++){
        printf("%-*c", W, 'A' + i);
    }
}

void columns(){
    printf("%-*s", Spacing, ""); // prints the number of columns for the data
    for(int i = 0; i < maximum; i++){
        printf("%-*c", W, 'A' + i);
    }
}

void data1(){
    for(int c = 0; c < maximum; c++)
    snprintf(text[c], 32, "%d - %d", low[c], high[c]); // prints range and f

    printf("\n");
    printf("%-*s", Spacing, "Range:");
    for (int i = 0; i < maximum; i++) {
        printf("%-*s", W, text[i]);
    }

    printf("\n");

    printf("%-*s", Spacing, "f");
    for(int j = 0; j < maximum; j++){
        printf("%-*d", W, fvalues[j]);
    }
    printf("\n");
}

void data2(){
    data1(); // prints the full spreadsheet display (x, fx, <cf, Range Boundaries)

    // x = midpoint of the range
    printf("%-*s", Spacing, "x");
    for(int c = 0; c < maximum; c++){
        printf("%-*.1f", W, (low[c] + high[c]) / 2.0);
    }
    printf("\n");

    // fx = f * x
    printf("%-*s", Spacing, "fx");
    for(int c = 0; c < maximum; c++){
        printf("%-*.1f", W, fvalues[c] * (low[c] + high[c]) / 2.0);
    }
    printf("\n");

    // <cf = less-than cumulative frequency
    printf("%-*s", Spacing, "<cf");
    for(int c = 0; c < maximum; c++){
        cf += fvalues[c];
        printf("%-*d", W, cf);
    }
    printf("\n");

    // Range Boundaries = lower - 0.5 to upper + 0.5
    printf("%-*s", Spacing, "Range Boundaries");
    for(int c = 0; c < maximum; c++){
        snprintf(text[c], 32, "%.1f-%.1f", low[c] - 0.5, high[c] + 0.5);
        printf("%-*s", W, text[c]);
    }
    printf("\n");
}

void calculateStats(){ // calculates the mean, median, and mode
    int idx[MAX_COLS];
    for(int i = 0; i < maximum; i++) idx[i] = i;

    // sort class indices by lower limit, ascending
    for(int i = 0; i < maximum - 1; i++){
        for(int j = 0; j < maximum - i - 1; j++){
            if(low[idx[j]] > low[idx[j + 1]]){
                int t = idx[j];
                idx[j] = idx[j + 1];
                idx[j + 1] = t;
            }
        }
    }

    // N = total frequency, sum of fx
    int N = 0;
    double sumfx = 0;
    for(int c = 0; c < maximum; c++){
        N += fvalues[c];
        sumfx += fvalues[c] * (low[c] + high[c]) / 2.0;
    }

    if(N == 0){
        printf("Total frequency is 0, cannot calculate.\n");
        return;
    }

    // ---- Mean = sum(fx) / N ----
    double mean = sumfx / N;

    // ---- Median = LB + ((N/2 - <cf before) / f) * i ----
    double half = N / 2.0;
    int cum = 0, cfBefore = 0, m = 0;
    for(int k = 0; k < maximum; k++){
        int c = idx[k];
        if(cum + fvalues[c] >= half){
            m = k;
            cfBefore = cum;
            break;
        }
        cum += fvalues[c];
    }
    int mc = idx[m];
    double width = high[mc] - low[mc] + 1;      // class width (i)
    double LBm = low[mc] - 0.5;                 // lower boundary
    double median = LBm + ((half - cfBefore) / fvalues[mc]) * width;

    // ---- Mode = LB + (d1 / (d1 + d2)) * i ----
    int mk = 0;
    for(int k = 1; k < maximum; k++){
        if(fvalues[idx[k]] > fvalues[idx[mk]]) mk = k;
    }
    int mo = idx[mk];
    int fprev = (mk > 0) ? fvalues[idx[mk - 1]] : 0;
    int fnext = (mk < maximum - 1) ? fvalues[idx[mk + 1]] : 0;
    int d1 = fvalues[mo] - fprev;
    int d2 = fvalues[mo] - fnext;
    double wMode = high[mo] - low[mo] + 1;

    printf("\nMean   = %.2f\n", mean);
    printf("Median = %.2f\n", median); //credits & special thanks to MMW
    if(d1 + d2 == 0)
        printf("Mode   = cannot be computed (d1 + d2 = 0)\n");
    else
        printf("Mode   = %.2f\n", (low[mo] - 0.5) + ((double)d1 / (d1 + d2)) * wMode);
}

void filesave(FILE *fp){
    fprintf(fp, "%-*s", Spacing, "");
    for(int i = 0; i < maximum; i++){ // file saving the columns ABCD
        fprintf(fp, "%-*c", W, 'A' + i);
    }

    fprintf(fp, "\n");

    for(int c = 0; c < maximum; c++) 
    snprintf(text[c], 32, "%d - %d", low[c], high[c]);

    fprintf(fp, "\n");
    fprintf(fp, "%-*s", Spacing, "Range:"); // file saving the range
    for (int i = 0; i < maximum; i++) {
        fprintf(fp, "%-*s", W, text[i]);
    }

    fprintf(fp, "\n");

    fprintf(fp, "%-*s", Spacing, "f"); // file saving f 
    for(int j = 0; j < maximum; j++){ 
        fprintf(fp, "%-*d", W, fvalues[j]);
    }
    fprintf(fp, "\n");

    fprintf(fp, "%-*s", Spacing, "x"); // file saving x
    for(int i = 0; i < maximum; i++){
        fprintf(fp, "%-*.1f", W, (low[i] + high[i]) / 2.0);
    }
    fprintf(fp, "\n");

    fprintf(fp, "%-*s", Spacing, "fx"); // saving fx file
    for(int c = 0; c < maximum; c++){
        fprintf(fp, "%-*.1f", W, fvalues[c] * (low[c] + high[c]) / 2.0);
    }
    fprintf(fp, "\n");

    int cum;

    fprintf(fp, "%-*s", Spacing, "<cf"); // file saves <cf
    for(int c = 0; c < maximum; c++){
        cum += fvalues[c];
        fprintf(fp, "%-*d", W, cum);
    }
    fprintf(fp, "\n");
    
    fprintf(fp, "%-*s", Spacing, "Range Boundaries"); // file saves RB
    for(int c = 0; c < maximum; c++){
        snprintf(text[c], 32, "%.1f-%.1f", low[c] - 0.5, high[c] + 0.5);
        fprintf(fp, "%-*s", W, text[c]);
    }
    fprintf(fp, "\n");

    // ---- sort class indices ascending by lower limit ----
    int idx[MAX_COLS];
    for(int i = 0; i < maximum; i++) idx[i] = i;
    for(int i = 0; i < maximum - 1; i++){
        for(int j = 0; j < maximum - i - 1; j++){
            if(low[idx[j]] > low[idx[j + 1]]){
                int t = idx[j]; idx[j] = idx[j + 1]; idx[j + 1] = t;
            }
        }
    }
    // ---- N and sum of fx ----
    int N = 0;
    double sumfx = 0;
    for(int i = 0; i < maximum; i++){
        N += fvalues[i];
        sumfx += fvalues[i] * (low[i] + high[i]) / 2.0;
    }
    if(N == 0){
        fprintf(fp, "\nTotal frequency is 0, cannot calculate.\n");
        return;
    }

    // ---- Mean ----
    double mean = sumfx / N;

    // ---- Median ----
    double half = N / 2.0;
    int cfBefore = 0, m = 0;
    cum = 0;
    for(int k = 0; k < maximum; k++){
        if(cum + fvalues[idx[k]] >= half){ m = k; cfBefore = cum; break; }
        cum += fvalues[idx[k]];
    }
    int mc = idx[m];
    double median = (low[mc] - 0.5) + ((half - cfBefore) / fvalues[mc]) * (high[mc] - low[mc] + 1);

    // ---- Mode ----
    int mk = 0;
    for(int k = 1; k < maximum; k++)
        if(fvalues[idx[k]] > fvalues[idx[mk]]) mk = k;
    int mo = idx[mk];
    int d1 = fvalues[mo] - ((mk > 0) ? fvalues[idx[mk - 1]] : 0);
    int d2 = fvalues[mo] - ((mk < maximum - 1) ? fvalues[idx[mk + 1]] : 0);

    fprintf(fp, "\nMean   = %.2f\n", mean);
    fprintf(fp, "Median = %.2f\n", median);
    if(d1 + d2 == 0)
        fprintf(fp, "Mode   = cannot be computed (d1 + d2 = 0)\n");
    else
        fprintf(fp, "Mode   = %.2f\n",
                (low[mo] - 0.5) + ((double)d1 / (d1 + d2)) * (high[mo] - low[mo] + 1));

}

int main(){

    char confirmation;
    char repeat;
    char confirmation2;
    char repeat2;
    char ans;

    do{
        repeat2 = 'N'; //default

        do{
            printf("Enter Number of Columns: ");
            scanf("%d", &maximum);

            for(int c = 0; c < maximum; c++){
                printf("Enter Two Values (Example: 50 - 50): ");
                if (scanf("%d - %d", &low[c], &high[c]) != 2) {
                    printf("Invalid input.\n");
                    return 1;
                }
            }

            for(int j = 0; j < maximum; j++){
                printf("Enter F Values: ", 'A' + j);
                if(scanf("%d", &fvalues[j]) != 1){
                    printf("Invalid input.\n");
                    return 1;
                }
            }

            printf("\n");
            columns();
            data1();
            printf("\n");

            printf("Confirm Spreadsheet? (Y/N): ");
            scanf(" %c", &confirmation);
            printf("\n");

            if(confirmation == 'N' || confirmation == 'n'){
                printf("Repeat the Program? (Y/N): ");
                scanf(" %c", &repeat);
                printf("\n");

                if(repeat != 'Y' && repeat != 'y'){
                    return 0; // No = end the program
                }
            }

        }while(confirmation == 'N' || confirmation == 'n');

        // full table
        columns();
        data2();
        printf("\n");

        // mean, median, mode
        printf("Calculate Mean, Median, Mode? (Y/N): ");
        scanf(" %c", &confirmation2);

        if(confirmation2 == 'Y' || confirmation2 == 'y'){
            calculateStats(); // 3ms
            printf("\n");

            printf("========================================================================================================================\n");

            filesave(stdout);

            getchar();
            printf("Save File? (Y/N): ");
            scanf("%c", &ans);

            if(ans == 'Y' || ans == 'y'){
                FILE *file = fopen("DataSave.txt", "w");
                if(file == NULL){
                    printf("Error. Could not open file.\n");
                    return 1;
                }
                filesave(file);
                fclose(file);

                printf("\nData Saved to File.\n");
                printf("\nEnd of Program.");
                return 0;
            } else{
                printf("\nEnd of Program.");
                return 0;
            }
        }
        else if(confirmation2 == 'N' || confirmation2 == 'n'){
            printf("\nRepeat the Program? (Y/N): ");
            scanf(" %c", &repeat2);
            printf("\n");
        }

    }while(repeat2 == 'Y' || repeat2 == 'y'); // Y restarts everything


    return 0;
}