/*
Made by Emile Sercu
Memory Simulator
This program simulates three types of CPU cache: direct-mapped, set-associative, and fully associative
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//cache setup
#define cache_blocks 8
#define block_size 2
#define SET 4
#define LINE 2 



/*get the index and tag from the block*/
/*only gets used for direct mapped*/
static inline int get_block_index(int address) {
    return (address >> 1) & 0x7;
}
static inline int get_block_tag(int address) {
    return address >> 4;
}


/*cache line*/
typedef struct {
    int valid;
    int tag;
    int lru; // least recently used, the lower the value, the newer the block
} cache_block;

/*direct-mapped cache, use index to select line, valid is a hit, when it misses it replaces the line*/
void direct_mapped_cache(void){
    cache_block cache[cache_blocks];

    //initialize cache
    //start with all cache lines equal to 0
    for (int i = 0; i < cache_blocks; i++) {
        cache[i].valid = 0;
        cache[i].tag = 0;
        cache[i].lru = 0;
    }

    //declare variables for cache and their values
    char type;
    int address;
    int misses = 0;

    /*scan the input, %c checks for read or write, %d for address
    if it is equal to 2, it means we can use the line for processing 
    read/write: address*/
    while(scanf(" %c: %d", &type, &address) == 2) {
        //get index and tag
        int index = get_block_index(address);
        int tag = get_block_tag(address);

        //check for hit
        int hit = cache[index].valid && (cache[index].tag == tag);

        //when it's not a hit, add a miss and update the cache line
        if (!hit) {
            misses++;
            cache[index].valid = 1;
            cache[index].tag = tag;
        }

        //print the result read/write: address -> hit/miss (tag, index)
        printf("%c: %d -> %s (tag %d, index %d) \n ", type, address, hit? "hit": "miss", tag, index);
    }
    //at the end of the loop print the total amount of misses
    printf("Total misses: %d\n", misses);
}

/*set-associative, get the index, 
map to a set so index 0 and 4 both map to set 0, 
we store 2 lines 'set' and 'LINE', 
we also integrate the LRU 0=most recently used, and the lager values are older*/
void set_associative_cache(void){
    cache_block cache[SET][LINE];

    //initialize cache
    //start with all cache lines equal to 0
    for (int i = 0; i < SET; i++) {
        for (int j = 0; j < LINE; j++) {
            cache[i][j].valid = 0;
            cache[i][j].tag = 0;
            cache[i][j].lru = 0;
        }
    }

    //declare variables for cache
    char type;
    int address;
    int misses = 0;

    /*scan the input, %c checks for read or write, %d for address
    if it is equal to 2, it means we can use the line for processing 
    read/write: address*/
    while (scanf(" %c: %d", &type, &address) == 2) {
        //calculate block number, set and tag
        int BlockNumber = address / block_size;
        int set = BlockNumber % SET;
        int tag = BlockNumber / SET;
        //set initial hit values
        int hit = 0;
        int hit_line = -1;

        //check for hit 
        for (int j = 0; j < LINE; j++) {
            //look for the right sturcture in the set
            //if it is valid and tag matches, it's a hit
            if (cache[set][j].valid && cache[set][j].tag == tag) {
                hit = 1;
                hit_line = j;
                break;
            }
        }
        
        //if hit, update lru
        if (hit){
            int old_lru = cache[set][hit_line].lru;
            cache[set][hit_line].lru = 0;

            for (int j = 0; j < LINE; j++) {
                //if integer is equal to hit_line, we dont need to update
                if (j == hit_line) continue;
                //update lru value
                if (cache[set][j].valid && cache[set][j].lru < old_lru) 
                    cache[set][j].lru++;

            }

        //if miss, use lru and update cache
        } else{
            misses++;
            int lru_line = -1;

            //empty LINE check
            for (int j = 0; j < LINE; j++) {
                if (!cache[set][j].valid) {
                    lru_line = j;
                    break;
                }
            }
            //if no empty LINE, max lru
            if (lru_line == -1) {
                int max_lru = -1;
                //update lru value
                for (int j = 0; j < LINE; j++) {
                    //
                    if (cache[set][j].lru > max_lru) {
                        max_lru = cache[set][j].lru;
                        lru_line = j;
                    }
                }
            }
            //update the cache variable values
            cache[set][lru_line].valid = 1;
            cache[set][lru_line].tag = tag;
            cache[set][lru_line].lru = 0;

            //update lru values
            for (int j = 0; j < LINE; j++) {
                //if integer is equal to lru_line, we dont need to update
                if (j == lru_line) continue;
                //if it's valid we need to update the lru value
                if (cache[set][j].valid) 
                    cache[set][j].lru++;
            }
            
            hit_line = lru_line;
    
        }
        //print the result read/write: address -> hit/miss (tag, index)
        printf("%c: %d -> %s (tag %d, set %d, line %d)\n", type, address, hit? "hit": "miss", tag, set, hit_line);

    }
    //at the end of the loop print the total amount of misses
    printf("Total misses: %d\n", misses);

}

/*full associative, only need the tag, lru is similar to set-associative*/
void full_associative_cache(void){
    cache_block cache[cache_blocks];

    for (int i = 0; i < cache_blocks; i++) {
        cache[i].valid = 0;
        cache[i].tag = 0;
        cache[i].lru = 0;
    }

    //declare variables for cache
    char type;
    int address;
    int misses = 0;

    /*scan the input, %c checks for read or write, %d for address
    if it is equal to 2, it means we can use the line for processing 
    read/write: address*/
    while (scanf(" %c: %d", &type, &address) == 2) {
        int BlockNumber = address / block_size;
        int tag = BlockNumber;
        //set initial hit values
        int hit = 0;
        int hit_index = -1;

        //check for hit
        for (int i = 0; i < cache_blocks; i++) {
            //look for the right sturcture in the set
            //if it is valid and tag matches, it's a hit
            if (cache[i].valid && cache[i].tag == tag) {
                hit = 1;
                hit_index = i;
                break;
            }
        }

        //if hit, update lru
        if (hit){
            int old_lru = cache[hit_index].lru;
            cache[hit_index].lru = 0;

            //update lru value
            for (int i = 0; i < cache_blocks; i++) {
                if (i == hit_index) continue;
                if (cache[i].valid && cache[i].lru < old_lru) 
                    cache[i].lru++;

            }

        //if miss, use lru and update cache
        } else{
            misses++;
            int lru_index = -1;

            //check for LINE value
            for (int i = 0; i < cache_blocks; i++) {
                if (!cache[i].valid) {
                    lru_index = i;
                    break;
                }
            }

            //if LINE is -1, we use the max lru
            if (lru_index == -1) {
                int max_lru = -1;
                for (int i = 0; i < cache_blocks; i++) {
                    if (cache[i].lru > max_lru) {
                        max_lru = cache[i].lru;
                        lru_index = i;
                    }
                }
            }

            //update the cache variable values
            cache[lru_index].valid = 1;
            cache[lru_index].tag = tag;
            cache[lru_index].lru = 0;

            //update lru values
            for (int i = 0; i < cache_blocks; i++) {
                //if integer is equal to lru_index, we dont need to update
                if (i == lru_index) continue;
                //if it's valid we need to update the lru value
                if (cache[i].valid) 
                    cache[i].lru++;
            }
            
            hit_index = lru_index;
    
        }
        //print the result read/write: address -> hit/miss (tag, index)
        printf("%c: %d -> %s (tag %d, line %d)\n", type, address, hit? "hit": "miss", tag, hit_index);
    }
    //at the end of the loop print the total amount of misses
    printf("Total misses: %d\n", misses);
}

//main loop to select cache type
int main(int argc, char *argv[]){
    //if their are not 2 arguments, print usage
    if (argc != 2) {
        fprintf(stderr, "Usage: %s [direct|set|full]\n", argv[0]);
        return 1;
    }

    //select cache type by typing argument
    //type either: direct, set, full; in command prompt
    if (strcmp(argv[1], "direct") == 0) {
        direct_mapped_cache();
    } else if (strcmp(argv[1], "set") == 0) {
        set_associative_cache();
    } else if (strcmp(argv[1], "full") == 0) {
        full_associative_cache();

    //handeling for typing errors
    } else {
        fprintf(stderr, "unknown: %s\n", argv[1]);
        return 1;
    }

    return 0;
}


//sources
//https://coffeebeforearch.github.io/2020/12/16/cache-simulator.html
//https://www.cs.cmu.edu/afs/cs/academic/class/15740-f03/public/simplescalar/ss3/sim-cache.c
