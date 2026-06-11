#include <iostream>
using namespace std;
/* run this program using the console pauser or add your own getch, system("pause") or input loop */
    // ===== Doubly Linked List =====
    struct Song {
        int id;
        Song* prev;
        Song* next;
    };
    // ===== Stack =====
    struct Stack{
        int id;
        Stack* next;
    };
    // ===== Queue =====
    struct Queue {
        int id;
        Queue* next;
    };
    // ===== Tree =====
    struct Tree {
        int id;
        Tree* left;
        Tree* right;
    };
class Playlist {
    Tree* root;
    Song* head;
    Song* current;
    Stack* top;
    Queue* front;
    Queue* rear;
    private:
        // ===== Stack Push =====
    void push(int id) {
        Stack* st = new Stack;
        st->id = id;
        st->next = top;
        top = st;
    }
    // ===== Tree Insert =====
    Tree* insertTree(Tree* tem, int id) {
        if (tem == NULL) {
            Tree* tr = new Tree;
            tr->id = id;
            tr->left =NULL;
            tr->right = NULL;
            return tr;
        }
        if (id < tem->id)
            tem->left = insertTree(tem->left, id);
        else
            tem->right = insertTree(tem->right, id);
        return tem;
    }
    // ===== Tree Search =====
    void searchTree(Tree* temp, int key) {
        if (temp == NULL) {
            cout << "Song not found\n";
            return;
        }
        if (temp->id == key) {
            cout << "Song Found: " << temp->id << endl;
            return;
        }
        if (key < temp->id)
            searchTree(temp->left, key);
        else
            searchTree(temp->right, key);
    }
    public:
    // ===== Constructor =====
	Playlist(){
		head=NULL;
		current=NULL;
		top=NULL;
		front=NULL;
		rear=NULL;
		root=NULL;
	}	
    // ===== Add Song =====
    void addSong(int id) {
        Song* s = new Song;
        s->id = id;
        s->next = NULL;
        s->prev = NULL;
        if (head == NULL)
            head = s;
        else {
            Song* temp = head;
            while (temp->next != NULL)
                temp = temp->next;
            temp->next = s;
            s->prev = temp;
        }
        root = insertTree(root, id);
        cout << "Song Added\n";
    }
    // ===== Display Playlist =====
    void display() {
        Song* temp = head;
        while (temp != NULL) {
            cout << temp->id << endl;
            temp = temp->next;
        }
    }
    // ===== Play Next =====
    void playNext() {
        if (current == NULL)
            current = head;
        else if (current->next != NULL)
            current = current->next;
        else {
            cout << "End of playlist\n";
            return;
        }
        cout << "Now Playing: " << current->id << endl;
        push(current->id);
    }
    // ===== Play Previous =====
    void playPrevious() {
        if (current == NULL || current->prev == NULL) {
            cout << "No previous song\n";
            return;
        }
        current = current->prev;
        cout << "Now Playing: " << current->id << endl;
        push(current->id);
    }
    // ===== Show Recently Played =====
    void showRecent() {
        Stack* temp = top;
        while (temp != NULL) {
            cout << temp->id << endl;
            temp = temp->next;
        }
    }
    // ===== Add Up Next =====
    void addUpNext(int id) {
        Queue* q = new Queue;
        q->id = id;
        q->next = NULL;
        if (rear == NULL){
        	front =q;
            rear = q;
		}
        else {
            rear->next = q;
            rear = q;
        }
    }
    // ===== Show Up Next =====
    void showQueue() {
        Queue* temp = front;
        while (temp != NULL) {
            cout << temp->id << endl;
            temp = temp->next;
        }
    }
    // ===== Search Song =====
    void searchSong(int key) {
        searchTree(root, key);
    }
    // ===== Repeat Song =====
    void repeatSong() {
    if (current == NULL) {
        cout << "No song is playing\n";
        return;
    }
    cout << "Repeating Song: " << current->id << endl;
    push(current->id);
    }
    // ===== AutomaticallyPlay Song =====
    void playFromQueue() {
    if (front == NULL) {
        cout << "Queue empty\n";
        return;
    }
    int id = front->id;
    Queue* temp = front;
    front = front->next;
    if (front == NULL)
        rear = NULL;
    delete temp;
    Song* s = head;
    while (s != NULL) {
        if (s->id == id) {
            current = s;
            cout << "Now Playing from Queue: " << current->id << endl;
            push(current->id);
            return;
        }
        s = s->next;
    }
    cout << "Song not found in playlist\n";
    }
    // ===== Skip Song =====
    void skipToSong(int id) {
    Song* temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            current = temp;
            cout << "Skipped to Song: " << current->id << endl;
            push(current->id);
            return;
        }
        temp = temp->next;
    }
    cout << "Song not found\n";
    }
};
// ===== MAIN =====
int main(int argc, char** argv) {
    Playlist music;
    int choice, id;
    do {
        cout << "\n--- Music Playlist Manager ---\n";
        cout << "1. Add Song\n";
        cout << "2. Display Playlist\n";
        cout << "3. Play Next\n";
        cout << "4. Play Previous\n";
        cout << "5. Recently Played\n";
        cout << "6. Add Up Next\n";
        cout << "7. Show Up Next\n";
        cout << "8. Search Song\n";
        cout << "9. Repeat Song\n";
        cout << "10. Automatically Play Song\n";
        cout << "11. Skip Song\n";
        cout << "12. Exit\n";
        cin >> choice;
        switch (choice) {
        case 1:
            cout << "Enter Song ID: ";
            cin >> id;
            music.addSong(id);
            break;
        case 2:
            music.display();
            break;
        case 3:
            music.playNext();
            break;
        case 4:
            music.playPrevious();
            break;
        case 5:
            music.showRecent();
            break;
        case 6:
            cout << "Enter Song ID: ";
            cin >> id;
            music.addUpNext(id);
            break;
        case 7:
            music.showQueue();
            break;
        case 8:
            cout << "Enter Song ID: ";
            cin >> id;
            music.searchSong(id);
            break;
        case 9:
        	music.repeatSong();
            break;
        case 10:
        	music.playFromQueue();
            break;
        case 11:
        	cout << "Enter Song ID: ";
        	cin>>id;
        	music.skipToSong(id);
            break;
        default:
        	cout<<"Invalid choice\n";
        }
    } while (choice != 13);
	return 0;
}
