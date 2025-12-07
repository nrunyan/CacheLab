/**
* Author: Valerie Barker
* ID: 101889529
*/
#include "cachelab.h"
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <stdbool.h>
#include <getopt.h>

//data structures defined below main
struct Line;
struct Set;
struct Cache;
struct Node;
struct Queue;
//algorithms defined below main
int          check_cache(unsigned long address);
void set_line(struct Line* line, unsigned long tag);
void         enqueue(struct Queue* queue, struct Line* line);
struct Line* dequeue(struct Queue* queue);
void         update_use(struct Queue* queue, struct Line* line);
//global variables for simulator
static unsigned node_count;
static struct Cache* cache;
static int s;
static int E;
static int b;
static int v;
static char op;
static char* file;
static int misses;
static int hits;
static int evictions;
//Initialization functions
struct Cache* new_cache();
void free_cache(struct Cache* c);
void simulate(char* trace_file);
//Debug function
void print_debug(char* s);

int main(int argc, char* argv[])
{
  s = -1, E = -1, b = -1, v = 0;
  char arg;
  file = NULL;
  //Initialize Arguments
  while((arg = getopt(argc, argv, "vs:E:b:t:")) != -1) {
    switch(arg){
    case 'v':
      v = 1;
      break;
    case 's':
      s = atoi(optarg);
      break;
    case 'E':
      E = atoi(optarg);
      break;
    case 'b':
      b = atoi(optarg);
      break;
    case 't':
      file = optarg;
      break;
    default:
      printf("invalid argument, %c, \n", arg);
      return -1;
    }
  }
  cache = new_cache();
  simulate(file);
  printSummary(hits, misses, evictions);
  free_cache(cache);
  return 0;
}/**
 * Data structure for a Node
 * prevElem : the previous node in the queue
 * nextElem : the next node in the queue
 * 
 */
struct Node{
  struct Node* prev;
  struct Node* next;
  struct Line* line;
  unsigned idx;
};
/**
 * Data structure for holding a line of cache
 * tag : the tag of the memory held in this line
 * node : node in the queue holding the place of this line
 * valid_bit : 1 if valid, 0 if not
 **/
struct Line{
  long tag;
  struct Node* node;
  bool valid_bit;
};
/**
 * Data structure for a set in cache
 * queue : the queue for recently used lines for replacement policy
 * lines : the array of lines stored in this set 
 **/
struct Set{
  int dummy;
  struct Queue* queue;
  struct Line* lines;
};
/**
 * Data structure for cache
 * sets : an array of sets
 **/
struct Cache{
  int S;
  struct Set* sets;
};
/**
 * Structure for queue
 * root : root node for the queue
 **/
struct Queue{
  struct Node* root;
  int x;
};
/**
 * Algorithm for checking if an address is in cache
 * return 0 for hit, 1 for cold miss, 2 for miss + eviction
 **/
int check_cache(unsigned long address) {
  unsigned long CI = (address << (64 - b - s)) >> (64 - s);
  unsigned long CT = (address >> (b + s));
  struct Set* set = &(cache->sets[CI]);
  struct Line* line = NULL; //Matching line
  struct Line* invalid_line = NULL; //Invalid line for replacement
  for (int i = 0; i < E; i++){
    struct Line* l = &(set->lines[i]);
    if (l->valid_bit && l-> tag == CT) {
      line = l;
    } if (!l->valid_bit && !invalid_line) {
      invalid_line = l;
    }
  }
  if (line) { //Hit
    update_use(set->queue, line);
    print_debug("hit\n");
    hits++;
    return 0;
  }

  if (invalid_line) { //Cold Miss
    set_line(invalid_line, CT);
    enqueue(set->queue, invalid_line);
    misses++;
    print_debug("miss\n");
    return 1;
  }

  //Conflict Miss
  
  struct Line* LRU = dequeue(set->queue);
  set_line(LRU,CT);
  enqueue(set->queue, LRU);
  evictions++;
  misses++;
  print_debug("miss eviction\n");
  return 2;
}
/**
 * Algorithm for making an updated line of cache based on a tag
 * tag : tag of the memory
 **/
void set_line(struct Line* line, unsigned long tag){
  line->tag = tag;
  line->valid_bit = 1;
}
/**
 * Algorithm for queueing a line in the queue
 * line : the line to be queued
 **/
void enqueue(struct Queue* queue, struct Line* line){
  struct Node* node = line->node;
  node->line = line;
  struct Node* root = queue->root;
  //Splice node after MRU
  struct Node* MRU = queue->root->prev;
  MRU->next = node;
  node->prev = MRU;
  //Splice node before root
  node->next = root;
  root->prev = node;
}
/**
 * Algorithm for dequeuing a line from the queue
 * returns the least recently used line
 **/
struct Line* dequeue(struct Queue* queue){
  struct Node* root = queue->root;
  struct Node* LRU = root->next;
  struct Node* nextLRU = LRU->next;
  //Splice out LRU
  root->next = nextLRU;
  nextLRU->prev = root;
  //Return line in cache
  struct Line* lineAddress = LRU->line;
  return lineAddress;
}
/**
 * Algorithm for updating a line's use in the queue
 * line : the line to update
 **/
void update_use(struct Queue* queue, struct Line* line){
  struct Node* node = line->node;
  struct Node* prev = node->prev;
  struct Node* next = node->next;
  // printf("updating node has id %u, prev is %u, next is %u", node->idx, prev->idx, next->idx);
  //Splice out node
  prev->next = next;
  next->prev = prev;
  enqueue(queue, line);
}
/**
 * Method to construct a new cache
 **/
struct Cache* new_cache(){
  node_count = 0;
  //Allocate space for cache
  struct Cache* c = malloc(sizeof(struct Cache));
  c->S = (1 << s);
  //Allocate space for sets
  struct Set* setArr = malloc(c->S * sizeof(struct Set));
  c->sets = setArr;
  //Allocate space for lines
  for (int i = 0; i < c->S; i++) {
    struct Line* lineArr = malloc(E * sizeof(struct Line));
    //Allocate space for queue
    struct Queue* replacementQueue = malloc(sizeof(struct Queue));
    struct Node* dummy_root = malloc(sizeof(struct Node));
    c->sets[i].lines = lineArr;
    c->sets[i].queue = replacementQueue;
    c->sets[i].queue->root = dummy_root;
    dummy_root->next = dummy_root;
    dummy_root->prev = dummy_root;
    dummy_root->idx = 0;
    for (int j = 0; j < E; j++) {
      struct Node* n = malloc(sizeof(struct Node));
      n->idx = ++node_count;
      n->line = &(c->sets[i].lines[j]);
      c->sets[i].lines[j].node = n;
      c->sets[i].lines[j].tag = 0;
      c->sets[i].lines[j].valid_bit = 0;
    }
  }
  return c;
}
/**
 * Method to free memory used for cache sim
 * c : Cache to free
 **/
void free_cache(struct Cache* c) {
  struct Set* s = c->sets;
  for (int i = 0; i < c->S; i++) {
    struct Line* l = s[i].lines;
    struct Queue* q = s[i].queue;
    struct Node* r = s[i].queue->root;
    for (int j = 0; j < E; j++) {
      struct Node* n = s[i].lines[j].node;
      free(n);
    }
    free(r);
    free(q);
    free(l);
  }
  free(s);
  free(c);
}
void simulate(char* trace_file) {
    FILE *file = fopen(trace_file,"r");
    if (!file){
      printf("file input error\n");
      return;
    }
    unsigned long address;
    int size = 0;
    while (fscanf(file," %c %lx,%d", &op, &address, &size) == 3 ){
      if (op == 'I') continue;
      if (v) printf("%c %lx,%d ", op, address, size);
      if (op != 'M') check_cache(address);
      else {
        check_cache(address);
        check_cache(address);
      }
    }
    fclose(file);
}

void print_debug(char* s) {
  if (v) printf("%s",s);
}
