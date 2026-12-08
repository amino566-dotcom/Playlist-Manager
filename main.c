#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 30

typedef struct Song{
    int id;
    char name[MAX];
    char artist[MAX];
    int duration;
    struct Song *next;
}Song;
struct Song *head = NULL;
Song *createSong(){
    Song *new_song = malloc(sizeof(Song));

    if (new_song == NULL)
    {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    printf("Enter song ID: ");
    if (scanf("%d", &new_song->id) != 1)
    {
        free(new_song);
        return NULL;
    }
    getchar();

    printf("Enter song name: ");
    if (fgets(new_song->name, MAX, stdin) == NULL)
    {
        free(new_song);
        return NULL;
    }
    new_song->name[strcspn(new_song->name, "\n")] = '\0';

    printf("Enter artist name: ");
    if (fgets(new_song->artist, MAX, stdin) == NULL)
    {
        free(new_song);
        return NULL;
    }
    new_song->artist[strcspn(new_song->artist, "\n")] = '\0';

    printf("Enter duration (seconds): ");
    if (scanf("%d", &new_song->duration) != 1 ||
        new_song->duration <= 0)
    {
        printf("Invalid duration!\n");
        free(new_song);
        return NULL;
    }

    new_song->next = NULL;

    return new_song;
}

void addSongBeginning(Song **head)
{
    Song *new_song = createSong();

    if (new_song == NULL)
        return;

    new_song->next = *head;
    *head = new_song;
}


void addSongEnd(Song **head){

    Song *new_song = createSong();
    Song *temp = *head;
    if (new_song == NULL)
        return;

    if (*head == NULL){
        *head = new_song;
        return;
    }
    
    while(temp->next != NULL){
        temp = temp->next;
    }
    temp->next = new_song;
    
}

void addSongPosition(Song **head,int position){
    if (position < 1) {
        printf("Invalid position!\n");
        return;
    }
    Song *new_song = createSong();
    Song *temp = *head;
    if (new_song == NULL)
        return;

    if(position == 1){
        new_song->next = *head;
        *head = new_song;
        return;
    }

    if (*head == NULL){
        *head = new_song;
        return;
    }
    for (int i =0; i< position-1 && temp != NULL; i++){
        temp = temp->next;
    }
    if(temp == NULL ){
        printf("Invalid position!");
        free(new_song);
        return;
    }
    new_song->next = temp->next;
    temp->next = new_song;

    printf("Song inserted successfully!\n");
}

void deleteSongbiginning(Song **head){

    if(*head == NULL){
        printf("there is no song!\n");
        return;
    } 

    Song *del = *head;
    *head = (*head)->next;
    free(del);
    printf("First song deleted successfully!\n");
}

void deleteSongEnd(Song **head){
    if(*head == NULL){
        printf("List is empty!\n");
        return;
    } 
    Song *temp = *head;
    if(temp->next == NULL){
        free(temp);
        *head = NULL;
        return;
    }
    while (temp->next->next != NULL){
        temp = temp->next;
    }
    free(temp->next);
    printf("song deleted successfully!");
}

void deleteSongPosition(Song **head, int position){
    if(*head == NULL){
        printf("playlist is empty!");
        return;
    }
    if(position < 1){
        printf("unvalid position!");
        return;
    }
    if(position == 1){
        Song *temp = *head;
        *head = (*head)->next;
        free(temp);
        printf("deleted successfully!");
        return;
    }

    Song *temp = *head;
    for(int i = 1; i < position -1 && temp != NULL;i++){
        temp = temp->next;

    }

    if(temp == NULL || temp->next == NULL){
        printf("Invalid position!");
        return;
    }

    Song *del = temp->next;
    temp->next = del->next;
    free(del);
    printf("song deleted successfully");
}

Song *searchSongName(Song *head, char title[]){
    if(head == NULL){
        printf("the playlist is empty!");
    }
    Song *temp = head;
    while (temp!= NULL){
        if(strcmp(temp->name , title) == 0){
            printf("Song found.");
            return temp;
        }
        temp = temp->next;
    }
    printf("song does not exist!");
    
}
Song *searchSongId(Song *head,int id ){
    if(head == NULL){
        printf("the playlist is empty!");
    }
    Song *temp = head;
    while (temp!= NULL){
        if(temp->id == id){
            printf("Song found.");
            return temp;
        }
        temp = temp->next;
    }
    printf("song does not exist!");
}

void displayPlaylist(Song *head){
    if(head == NULL){
        printf("the playlist is empty.\n");
    }
    else{
        printf("\n========== MUSIC PLAYLIST ==========\n");
        Song *temp = head;
        while(temp != NULL){
            
            printf("ID : %d\n", temp->id);
            printf("Title: %s \n", temp->name);
            printf("Artist: %s \n",temp->artist);
            printf("DUration: %d s\n", temp->duration);
            printf("------------------\n");
            temp = temp->next;
        }
        printf("====================================\n");
    }
    
}

Song *findMiddle(Song *head){
    if(head == NULL){
        printf("the list is empty!");
        return NULL;
    }
    Song *slow = head;
    Song *fast = head->next;

    while(fast != NULL && fast->next != NULL){
        slow = slow->next;
        fast = fast->next->next;
    } 
    return slow;

}

Song *mergeByDuration(Song *a, Song *b){
    if (a == NULL)
        return b;

    if (b == NULL)
        return a;

    Song *result = NULL;

    if(a->duration <= b->duration){
        result = a;
        result->next = mergeByDuration(a->next, b);
    }
    else
    {
        result = b;
        result->next = mergeByDuration(a, b->next);
    }
    return result;
}

Song *mergeByalphabits(Song *a, Song *b){
    if (a == NULL)
        return b;

    if (b == NULL)
        return a;

    Song *result = NULL;

    if(strcmp(a->name ,b->name) <=0){
        result = a;
        result->next = mergeByalphabits(a->next, b);
    }
    else
    {
        result =b;
        result->next = mergeByalphabits(a, b->next);
    }
    return result;
}

Song *mergeSortByDuration (Song *head){
    if (head == NULL || head->next == NULL)
        return head;
    
    Song *middle = findMiddle(head);
    Song *secondHalf = middle->next;

    middle->next = NULL;
    Song *left = mergeSortByDuration(head);
    Song *right = mergeSortByDuration(secondHalf);

    return mergeByDuration(left, right);
}

Song *mergeSortByAlphabit(Song *head){
    if (head == NULL || head->next == NULL)
        return head;
    
    Song *middle = findMiddle(head);
    Song *secondHalf = middle->next;
    middle->next = NULL;

    Song *left = mergeSortByAlphabit(head);
    Song *right = mergeSortByAlphabit(secondHalf);

    return mergeByalphabits(left, right);

}

int coundSongs(Song *head){
    int counter =0;
    if (head == NULL){
        printf("the list is empty!");
        return 0;
    }
    Song *temp = head;
    while(temp != NULL){
        counter++;
        temp = temp->next;
    }
    return counter;
}

void reversePlaylist(Song **head){
    if (*head == NULL){
        printf("the list is empty!");
        return ;
    }

    Song *previous = NULL;
    Song *current = *head;
    Song *next = NULL;

    while(current != NULL){
        next = current->next;

        current->next= previous;

        previous = current;
        current = next;
    }
    *head = previous;
}

int main(){
    Song *head =NULL;
    int n;
    while (1){
        printf("----------PLAYLIST MANAGER----------\n");
        printf("1- Add song.\n");
        printf("2- Delete song.\n");
        printf("3- Search for song. \n");
        printf("4- Display the playlist. \n");
        printf("5- Sort the playlist by duration. \n");
        printf("6- Sort playlist alphabitically.\n");
        printf("7- Count songs.\n");
        printf("8- Reverse playlist.\n");
        printf("9- exit.\n");

        printf("enter the choice: ");
        scanf("%d", &n);
        if(n == 1){
            int add;
            while(1){
                printf("1- Add song at the biginning.\n");
                printf("2- Add song in a spesific position.\n");
                printf("3- Add song at the end.\n");
                
                printf("enter the choice: ");
                scanf("%d", &add);
                if(add == 1){
                    addSongBeginning(&head);
                    break;
                }
                else if(add == 2){
                    int position;
                    printf("enter the position: ");
                    scanf("%d", &position);
                    addSongPosition(&head, position);
                    break;
                }
                else if(add == 3){
                    addSongEnd(&head);
                    break;
                }
                else{
                    printf("enter a valid choice.\n");
                }
            }
            
            
        }
        else if(n ==2){
            int delete;
            while(1){
                printf("1- Delete song at the biginning.\n");
                printf("2- Delete song in a spesific position.\n");
                printf("3- Delete song at the end.\n");
                
                printf("enter the choice: ");
                scanf("%d", &delete);
                if(delete == 1){
                    deleteSongbiginning(&head);
                    break;
                }
                else if(delete == 2){
                    int position;
                    printf("enter the position: ");
                    scanf("%d", &position);
                    deleteSongPosition(&head, position);
                    break;
                }
                else if(delete == 3){
                    deleteSongEnd(&head);
                    break;
                }
                else{
                    printf("enter a valid choice.\n");
                }
            }
        }
        
        else if(n==3){
            int choice;
            while(1){
                printf("1- Search by name.\n");
                printf("2- Search by ID.\n");

                printf("enter your choice: ");
                scanf("%d", &choice);
                if(choice ==1){
                    char title[MAX];
                    printf("enter the title of song: ");
                    getchar();

                    fgets(title, MAX, stdin);
                    title[strcspn(title, "\n")] = '\0';

                    searchSongName(head, title);
                    break;
                }
                else if(choice ==2){
                    int id;
                    printf("enter the id of song: ");
                    if(scanf("%d", &id)== 1){
                        searchSongId(head ,id);
                        break;
                    }
                    else
                    {
                        printf("Invalid input! Please enter a number.\n");

                        while (getchar() != '\n');
                    }
                    
                }

            }
        }
        else if(n == 4){
            displayPlaylist(head);
            
        }
        else if(n ==5){
            head = mergeSortByDuration(&head);
            displayPlaylist(head);
        }
        else if(n == 6){
            head = mergeSortByAlphabit(&head);
            displayPlaylist(head);
        }
        else if(n == 7){
            int songNumbers = coundSongs(head);
            printf("number of songs: %d .\n", songNumbers);

        }
        else if(n == 8){
            reversePlaylist(&head);
            displayPlaylist(head);
        }
        else if (n == 9){
            break;
        }
        else{
            printf("enter a valid number please.\n");
        }
    }

    return 0;
}