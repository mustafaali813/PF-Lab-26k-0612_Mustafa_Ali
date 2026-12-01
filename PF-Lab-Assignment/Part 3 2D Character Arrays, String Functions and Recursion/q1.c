#include<stdio.h>
#include<string.h>
int binarysearch(char book[][50],int left, int right, char key[]){
    if(left>right){
        return -1;
    }
    int mid = left +(right-left)/2;
    int result = strcmp(book[mid],key);
    if(result == 0){
        return mid;
    }
    if(result > 0){
        return binarysearch(book,left,mid-1,key);
    }
    return binarysearch(book,left,mid+1,key);
}
int main(){
    int n;
    char book[20][50];
    char temp[50];
    char key[50];
    printf("Enter the number of books you want to add maximum 20: ");
    scanf("%d", &n);
    if(n<1 || n>20){
        printf("Invalid Input! Number of books must be in between 1-20..\n");
        return 1;
    }
    printf("Enter Book Titles without spaces:\n");
    for(int i =0; i<n; i++){
        printf("BOOK %d:", i+1);
        scanf("%49s", book[i]);
    }
    for(int i=0; i<n-1; i++){
        for(int j=0; j<n-i-1; j++){
            if(strcmp(book[j],book[j+1])>0){
                strcpy(temp, book[j]);
                strcpy(book[j],book[j+1]);
                strcpy(book[j+1],temp);
            }
        }
    }
    printf("Alphabatically Sorted list:\n");
    for(int i=0; i<n; i++){
        printf("%d. %s\n",i+1,book[i]);
    }
    printf("Enter the title of book you want to search: ");
    scanf("%49s", key);
    int position = binarysearch(book,0,n-1,key);
    if(position != -1){
        printf("Book fount at position %d\n!",position +1);
    }
    else{
        printf("Book Not Found!\n");
    }
    return 0;
}