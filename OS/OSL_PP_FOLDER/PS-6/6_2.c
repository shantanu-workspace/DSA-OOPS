#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_FRAMES 3

void printFrames(int frames[], int f){
  for(int i = 0 ; i < f; i++){
    if(frames[i] == -1){
      printf(" - ");
    } else {
      printf(" %d ", frames[i]);
    }
  }
}

void fifo(int ref[], int n,  int frames){
  int pagefault = 0, index = 0;
  int *mem = (int *)malloc(frames * sizeof(int));

  for(int i = 0 ; i < frames; i++) mem[i] = -1;

  printf("\n==============FIFO REPLACEMENT ALGORITHM==============\n");

  for(int i = 0 ; i < n ; i++){
    int hit = 0 , page = ref[i] ;

    for(int j = 0 ; j < frames ; j++){
      if(mem[j] == page){
        hit = 1;
        break;
      }
    }

    if(!hit){
      mem[index] = page;
      index = (index + 1) % MAX_FRAMES;
      pagefault++;
    }

    printf("REF %d : \t", page);
    printFrames(mem, frames);
    printf(hit? "  HIT\n" : "  MISS\n");
  }

  int totalhits = n - pagefault;

  printf("\nTotal PageFaults: %d\n", pagefault);
  printf("Total Hits: %d\n", totalhits);
}

void optimal(int ref[], int n,  int frames){
  int pagefaults = 0;
  int *mem = (int *)malloc(frames * sizeof(int));

  for(int i = 0 ; i < frames; i++) mem[i] = -1;

  printf("\n==============OPTI REPLACEMENT ALGORITHM==============\n");

  for(int i = 0 ; i < n ; i++){
    int page = ref[i], hit = 0;

    for(int j = 0 ; j < frames ; j++){
      if(mem[j] == page){
        hit = 1;
        break;
      }
    }

    if(!hit){
      int replace = -1, farthest = i;
      for(int j = 0 ; j < frames; j++){
        int k;
        for(k = i + 1; k < n ; k++){
          if(mem[j] == ref[k]){
            break;
          }
        }

        if(k > farthest){
          farthest = k;
          replace = j;
        }
      }
      if(replace == -1) replace = 0;

      mem[replace] = page;
      pagefaults++;
    }

    printf("REF %d : \t", page);
    printFrames(mem, frames);
    printf(hit? "  HIT\n" : "  MISS\n");
  }

  int totalhits = n - pagefaults;

  printf("\nTotal PageFaults: %d\n", pagefaults);
  printf("Total Hits: %d\n", totalhits);
}

void lru(int ref[], int n,  int frames){
  int pagefaults = 0;
  int *mem = (int *)malloc(frames * sizeof(int));
  int *last_used = (int*) malloc(frames * sizeof(int));

  for(int i = 0 ; i < frames; i++){
    mem[i] = -1;
    last_used[i] = -1;
  }

  printf("\n==============LRU  REPLACEMENT ALGORITHM==============\n");

  for(int i = 0 ; i < n; i++){
    int page = ref[i], hit = 0;

    for(int j = 0 ; j < frames ; j++){
      if(mem[j] == page){
        hit = 1;
        last_used[j] = i;
        break;
      }
    }

    if(!hit){
      int replace = -1, lru = i;
      for(int j = 0 ; j < frames ; j++){
      //if the frame is empty;
        if(mem[j] == -1){
          replace = j;
          break;
        } 
        if(last_used[j] < lru){
          lru = last_used[j];
          replace = j;
        }
      }

      mem[replace] = page;
      last_used[replace] = i;
      pagefaults++;
    }

    printf("REF %d : \t", page);
    printFrames(mem, frames);
    printf(hit? "  HIT\n" : "  MISS\n");
  }
  
  int totalhits = n - pagefaults;

  printf("\nTotal PageFaults: %d\n", pagefaults);
  printf("Total Hits: %d\n", totalhits);
}

int main(){
  int n;
  printf("Enter the number of Pages: ");
  scanf("%d", &n);
  int *ref = (int *)malloc(n * sizeof(int));

  printf("\nEnter the pages: ");
  for(int i = 0 ; i < n ; i++){
    scanf("%d", &ref[i]);
  }

  printf("\n==============PAGE REPLACEMENT ALGORITHMS==============\n");
  fifo(ref, n, MAX_FRAMES);
  lru(ref, n, MAX_FRAMES);
  optimal(ref, n, MAX_FRAMES);
}