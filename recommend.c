#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 20

typedef struct Restaurant{
    char name[100];
    char area[50];
    char mood[20];
    struct Restaurant *next;
}Restaurant;

Restaurant* hashTable[SIZE];

int hash(char *key){
    int sum = 0;
    for(int i=0;i<strlen(key);i++)
        sum += key[i];
    return sum % SIZE;
}

void insertRestaurant(char *name,char *area,char *mood){

    Restaurant *newNode = (Restaurant*)malloc(sizeof(Restaurant));

    strcpy(newNode->name,name);
    strcpy(newNode->area,area);
    strcpy(newNode->mood,mood);

    int index = hash(area);

    newNode->next = hashTable[index];
    hashTable[index] = newNode;
}

Restaurant* queue[50];
int front=-1,rear=-1;

void enqueue(Restaurant *r){
    if(front==-1)
        front=0;
    queue[++rear] = r;
}

Restaurant* dequeue(){
    if(front==-1 || front>rear)
        return NULL;
    return queue[front++];
}

typedef struct Mood{
    char mood[20];
    struct Mood *left,*right;
}Mood;

Mood* createMood(char *m){

    Mood *node = (Mood*)malloc(sizeof(Mood));

    strcpy(node->mood,m);

    node->left=NULL;
    node->right=NULL;

    return node;
}

void recommend(char *area,char *mood){

    int index = hash(area);

    Restaurant *temp = hashTable[index];

    while(temp!=NULL){

        if(strcmp(temp->area,area)==0 &&
           strcmp(temp->mood,mood)==0){

            enqueue(temp);
        }

        temp=temp->next;
    }

    Restaurant *r;

    while((r = dequeue()) != NULL){
        printf("%s\n", r->name);
    }
}

int main(int argc,char *argv[]){

    char *area = argv[1];
    char *mood = argv[2];

    for(int i=0;i<SIZE;i++)
        hashTable[i] = NULL;

    Mood *root = createMood("calm");
    root->left = createMood("relaxed");
    root->right = createMood("hungry");

    insertRestaurant("Writers Cafe","Mylapore","calm");
    insertRestaurant("Amethyst Cafe","Mylapore","calm");
    insertRestaurant("Cafe Sandy's","Mylapore","calm");
    insertRestaurant("The Brew Room","Mylapore","relaxed");

    insertRestaurant("Sangeetha Veg","Adyar","hungry");
    insertRestaurant("Murugan Idli Shop","T Nagar","relaxed");

    insertRestaurant("Pumpkin Tales","Alwarpet","calm");
    insertRestaurant("Benjarong","Teynampet","hungry");

    insertRestaurant("Ciclo Cafe","Kotturpuram","relaxed");
    insertRestaurant("Madras Square","Neelankarai","calm");

    insertRestaurant("Azzuri Bay","Adyar","relaxed");
    insertRestaurant("Soy Soi","Kotturpuram","hungry");

    recommend(area,mood);

    return 0;
}