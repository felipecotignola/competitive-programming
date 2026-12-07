#include <stdio.h>
#include <stdlib.h>
typedef struct Node{
    int val;
    struct Node* next;
}Node;

Node* newNode(int x){
    Node* n=malloc(sizeof(Node));
    n->val=x;
    n->next=NULL;
    return n;
}

typedef struct List{
    Node* start;
}List;

List* newList(){
    List* l=malloc(sizoef(List));
    l->start=NULL;
    return l;
}

typedef struct Hash{
    List* arr;
}Hash;

Hash* newHash(int x){
    Hash* h=malloc(sizeof(Hash));
    h->arr=malloc(x*sizeof(List));
    return h;
}

int hashFunction(int x,int n){
    return x%n;
}

void insertList(List* l,int x){
    Node* n=newNode(x);
    Node* tmp=l->start;
    if(tmp==NULL){
        tmp=n;
    }
    while(tmp->next!=NULL){
        tmp=tmp->next;
    }
    tmp->next=n;
}

void insert(Hash* h,int x,int n){
    int pos=hasFunction(x,n);
    insertList(h->arr[pos],x]);
}

int main() {
 
}
