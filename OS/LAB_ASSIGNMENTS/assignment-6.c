#include <stdio.h>
#include <string.h>



int search(int key, int frames[], int frame_size){
    for (int i = 0; i < frame_size; i++){
        if (frames[i] == key)
            return i;
    }
    return -1;
}

void Fifo(int refstring[], int string_size, int frames[], int frame_size){
    int miss = 0, hit = 0;
    int index = 0;

    for (int i = 0; i < string_size; i++){
        if (search(refstring[i], frames, frame_size) != -1){
            hit++;
        }
        else{
            frames[index] = refstring[i];
            index = (index + 1) % frame_size;
            miss++;
        }

        for (int j = 0; j < frame_size; j++){
            if (frames[j] != -1)
                printf(" %d ", frames[j]);
            else
                printf(" - ");
        }
        printf("\n");
    }
    printf("Total Hits = %d, Total Miss/PageFault = %d\n", hit, miss);
}

void LRU(int refstring[], int string_size, int frames[], int frame_size){
    int miss = 0, hit = 0;
    int recent[frame_size];
    for (int i = 0; i < frame_size; i++){
        recent[i] = -1;
    }

    for (int i = 0; i < string_size; i++){
        int pos = search(refstring[i], frames, frame_size);
        if (pos != -1){
            hit++;
            recent[pos] = i;
        }
        else{
            int min = 0;
            for (int j = 1; j < frame_size; j++){
                if (recent[j] < recent[min])
                    min = j;
            }
            
            frames[min] = refstring[i];
            recent[min] = i;
            miss++;
        }

        for (int j = 0; j < frame_size; j++){
            if (frames[j] != -1)
                printf(" %d ", frames[j]);
            else
                printf(" - ");
        }
        printf("\n");
    }
    printf("Total Hits = %d, Total Miss/PageFault = %d\n", hit, miss);
}

void Optimal(int refstring[], int string_size, int frames[], int frame_size){
    int miss = 0, hit = 0;

    for (int i = 0; i < string_size; i++){
        int pos = search(refstring[i], frames, frame_size);
        if (pos != -1){
            hit++;
        }
        else{
            int replace = -1, farthest = -1;

            for (int j = 0; j < frame_size; j++){
                int next = -1;
                for (int k = i + 1; k < string_size; k++){
                    if (frames[j] == refstring[k]){
                        next = k;
                        break;
                    }
                }

                if (next == -1){
                    replace = j;   // This frame won’t be used again
                    break;
                }

                if (next > farthest){
                    farthest = next;
                    replace = j;
                }
            }

            if (replace == -1)
                replace = 0;

            frames[replace] = refstring[i];
            miss++;
        }

        for (int j = 0; j < frame_size; j++){
            if (frames[j] != -1)
                printf(" %d ", frames[j]);
            else
                printf(" - ");
        }
        printf("\n");
    }
    printf("Total Hits = %d, Total Miss/PageFault = %d\n", hit, miss);
}


int main()
{
    int frame_size, string_size;

    printf("Enter the number of frames : ");
    scanf("%d", &frame_size);

    printf("Enter the length of reference string : ");
    scanf("%d", &string_size);

    int refstring[string_size], frames[frame_size];
    printf("Enter %d numbers in reference string : ", string_size);

    for (int i = 0; i < string_size; i++){
        scanf("%d", &refstring[i]);
    }
    printf("Input Reference String : ");

    for (int i = 0; i < string_size; i++){
        printf("%d", refstring[i]);
    }

    printf("\n\n");
    printf("Fifo Page Replacement : \n");

    for (int i = 0; i < frame_size; i++){
        frames[i] = -1;
    }

    Fifo(refstring, string_size, frames, frame_size);
    printf("\n");
    printf("Least Recently Used Page Replacement : \n");

    for (int i = 0; i < frame_size; i++){
        frames[i] = -1;
    }

    LRU(refstring, string_size, frames, frame_size);
    printf("\n");
    printf("Optimal Page Replacement : \n");

    for (int i = 0; i < frame_size; i++){
        frames[i] = -1;
    }

    Optimal(refstring, string_size, frames, frame_size);

    return 0;
}