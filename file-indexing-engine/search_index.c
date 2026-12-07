//RADU Eliza Andreea 315CC

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

//structura nodului in lista dublu inlantuita a fisierelor
typedef struct node_TDoubleLinkedList
{
    char ID[50];
    int scor;
    struct node_TDoubleLinkedList* prev;
    struct node_TDoubleLinkedList* next;
} node_TDoubleLinkedList;

//cream un fisier si il adaugam in lista de fisiere
node_TDoubleLinkedList *create_and_add_file_to_the_list
                        (node_TDoubleLinkedList **head, char *ID, int scor)
{
    node_TDoubleLinkedList *nou = malloc(sizeof(node_TDoubleLinkedList));
    strcpy(nou->ID, ID);
    nou->scor = scor;
    nou->prev = NULL;
    nou->next = NULL;
    if (*head == NULL) {
        *head = nou;
        return nou;
    }
    node_TDoubleLinkedList *curr = *head;
    while (curr->next != NULL) {
        curr = curr->next;
    }
    curr->next = nou;
    nou->prev = curr;
    return nou;
}

//structura nodului din lista de pointeri catre fisiere
typedef struct list_node
{
    node_TDoubleLinkedList *file;
    struct list_node *next;
} list_node;

//sterge referinta catre un fisier din nodul terminal al cuvantului
list_node *delete_ref(list_node *head, char *id)
{
    list_node *curr = head;
    list_node *prev = NULL;
    while (curr != NULL) {
        if (strcmp(curr->file->ID, id) == 0) {
            if (prev == NULL) {
                //stergem capul listei
                head = curr->next;
            } else {
                //trecem la urmatorul nod
                prev->next = curr->next;
            }
            //eliberam doar referinta
            free(curr);
            break;
        }
        prev = curr;
        curr = curr -> next;
    }
    return head;
}

//structura arborelui de cuvinte-cheie
typedef struct Trie
{
    struct Trie *child[27]; //26 litere + terminator
    struct list_node *File_list; //lista de fisiere care contin cuvantul-cheie
} Trie;

//initializarea arborelui
Trie *init()
{
    Trie *node = (Trie *)malloc(sizeof(Trie));
    for (int i = 0; i < 27; i ++) {
        node->child[i] = NULL;
    }
    node->File_list = NULL;
    return node;
}

//adaugarea unui cuvant-cheie in arbore si asocierea lui cu fisierul dat
void insert(Trie *root, const char *word, node_TDoubleLinkedList *file)
{
    Trie *curr = root;
    int i = 0;
    while (word[i]) {
        //calculam pozitia literei in alfabet
        int idx = word[i] - 'a';
        if (curr->child[idx] == NULL) {
            curr->child[idx] = init();
        }
        curr = curr->child[idx];
        i++;
    }
    //marcam finalul cuvantului folosind un pointer catre el insusi
    curr->child[26] = curr;
    //adaugam fisierul in lista de fisiere a nodului terminal
    list_node *nou = (list_node *)malloc(sizeof(list_node));
    nou->file = file;
    nou->next = curr->File_list;
    curr->File_list = nou;
}

//stergem fisierul din listele de referinta si
//returnam 1 daca nodul curent a devenit gol si trebuie sters
int remove_file_from_trie(Trie *node, char *id)
{
    if (node == NULL) {
        return 1;
    }
    int ok = 1; 
    int i;
    //verificam toti copiii
    for (i = 0; i < 26; i++) {
        if (node->child[i] != NULL) {
                if (remove_file_from_trie(node->child[i], id) == 1) {
                    free(node->child[i]);
                    node->child[i] = NULL;
                } else {
                    ok = 0; //nu il putem sterge, deoarece inca are copii
                }
        }
    }
    //ne-am intors in nodul curent si verificam lista de fisiere
    if (node->child[26] != NULL) {
        list_node *curr = node->File_list;
        list_node *prev = NULL;
        while (curr != NULL) {
            if (strcmp(curr->file->ID, id) == 0) {
                //am gasit fisierul, il scoatem din lista
                if (prev == NULL) {
                    node->File_list = curr->next;
                } else {
                    prev->next = curr->next;
                }   
                free(curr);
                break;
            }
            prev = curr;
            curr = curr->next;
        }
    }

    //verificam daca lista a devenit goala dupa stergere
    if (node->File_list == NULL) {
        node->child[26] = NULL;
    } else {
        ok = 0; //nu putem sa-l stergem, mai are copii
    }

    if (node->child[26] != NULL) {
        ok = 0;
    }
    if (ok == 1) {
        return 1; //putem sterge nodul
    }

    return 0;
}

//structura pentru max-heap
typedef struct {
    node_TDoubleLinkedList **elem;
    int size;
    int capacity;
} MaxHeap;

//initializam heap-ul
MaxHeap *init_heap(int capacity)
{
    MaxHeap* h = (MaxHeap*) malloc (sizeof(MaxHeap));
    h->elem = malloc(capacity * sizeof(node_TDoubleLinkedList*));
    h->size = 0;
    h->capacity = capacity;
    return h;
}

//inserarea unui fisier in heap
void insert_heap(MaxHeap *h, node_TDoubleLinkedList *file)
{
    //verificam daca heap-ul este plin
    if (h->size == h->capacity) {
        h->capacity *= 2;
        h -> elem = realloc (h->elem, 
                            h->capacity * sizeof(node_TDoubleLinkedList*));
    }
    int idx = h->size;
    h->elem[idx] = file;
    h->size++;

    int parent = (idx - 1) / 2;
    while (idx > 0) {
        //scorul mai mare inseamna prioritate mai mare
        //in caz de egalitate, ID-ul mai mic are prioritate mai mare
        if (h->elem[idx]->scor > h->elem[parent]->scor || 
            (h->elem[idx]->scor == h->elem[parent]->scor && 
            strcmp(h->elem[idx]->ID, h->elem[parent]->ID) < 0)) {
            //facem swap
            node_TDoubleLinkedList *aux = h->elem[idx];
            h->elem[idx] = h->elem[parent];
            h->elem[parent] = aux;

            idx = parent;
            parent = (idx - 1) / 2;
        } else {
            //elementul este acum pe pozitia corecta
            break;
        }
    }
}

//extragerea fisierului cel mai relevant si refacerea heap-ului
node_TDoubleLinkedList *extract_max(MaxHeap *h)
{
    if (h->size == 0) {
        return NULL;
    }
    node_TDoubleLinkedList *file_max = h->elem[0];

    //mutam iltimul element in radacina si micsoram dimensiunea
    h->elem[0] = h->elem[h->size - 1];
    h->size--;

    int idx = 0;
    while (1) {
        int idx_max = idx;
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;

        //verificam copilul stang respectand conditiile de scor si ID
        if (left < h->size) {
            if (h->elem[left]->scor > h->elem[idx_max]->scor ||
                (h->elem[left]->scor == h->elem[idx_max]->scor &&
                strcmp(h->elem[left]->ID, h->elem[idx_max]->ID) < 0)) {
                idx_max = left;
            }
        }

        //verificam si copilul drept 
        if (right < h->size) {
            if (h->elem[right]->scor > h->elem[idx_max]->scor ||
                (h->elem[right]->scor == h->elem[idx_max]->scor &&
                strcmp(h->elem[right]->ID, h->elem[idx_max]->ID) < 0)) {
                idx_max = right;
            }
        }

        if (idx_max != idx) {
            //facem swap
            node_TDoubleLinkedList *aux = h->elem[idx];
            h->elem[idx] = h->elem[idx_max];
            h->elem[idx_max] = aux;
            idx = idx_max;
        } else {
            break;
        }
    }
    return file_max;
}

//gasim lista de fisiere a unui cuvant
list_node *File_word_list(char *word, Trie *root)
{
    Trie *curr = root;
    int i = 0;
    while (word[i]) {
        int idx = word[i] - 'a';
        if (curr->child[idx] == NULL) {
            //cuvantul nu exista in arbore
            return NULL;
        }
        curr = curr->child[idx];
        i++;
    }

    if (curr->child[26] != NULL) {
        //returnam lista daca este marcat ca sfarsit de cuvant
        return curr->File_list;
    }
    //este doar un prefix, nu cuvant complet
    return NULL;
}

//aduna toate fisierele unice dintr-un subarbore intr-o lista noua
void all_files_from_subtree(Trie *node, list_node **new_list)
{
    if (node == NULL) {
        return;
    }
    //daca dam de un cuvant complet
    if (node->child[26] != NULL && node->File_list != NULL) {
        list_node *curr = node->File_list;
        while (curr != NULL) {
            int ok = 0;
            //verificam daca fisierul a fost deja adaugat in lista
            list_node *curr2 = *new_list;
            while (curr2 != NULL) {
                if (strcmp(curr2->file->ID, curr->file->ID) == 0) {
                    ok = 1;
                    break;
                }
                curr2 = curr2->next;
            }
            if (ok == 0) {
                //inseram fisierul nou in lista
                list_node *nou = (list_node *)malloc(sizeof(list_node));
                nou->file = curr->file;
                nou->next = *new_list;
                *new_list = nou;
            }
            curr = curr->next;
        }
    }
    int i;
    for (i = 0; i < 26; i++) {
        if (node->child[i] != NULL) {
            all_files_from_subtree(node->child[i], new_list);
        }
    }
}

//gasim lista de fisiere a unui prefix
list_node *File_prefix_list(char *prefix, Trie *root)
{
    Trie *curr = root;
    int i = 0;
    while (prefix[i]) {
        int idx = prefix[i] - 'a';
        if (curr->child[idx] == NULL) {
            //prefixul nu exista
            return NULL; 
        }
        curr = curr->child[idx];
        i++;
    }

    list_node *new_list = NULL;
    all_files_from_subtree(curr, &new_list);
    return new_list;
}

//afisam lexicografic id-urile fisierelor unui cuvant
void print_ids_in_order(list_node *word_list, FILE *fout)
{
    list_node *first = word_list;
    int ok = 0;
    while (ok == 0) {
        ok = 1;
        list_node *curr = first;
        while (curr != NULL && curr->next != NULL) {
            if (strcmp(curr->file->ID, curr->next->file->ID) > 0) {
                ok = 0;
                node_TDoubleLinkedList *aux = curr->file;
                curr->file = curr->next->file;
                curr->next->file = aux;
            }
            curr = curr->next;
        }
    }
    while (first != NULL) {
        fprintf(fout, " %s", first->file->ID);
        first = first->next;
    }
    fprintf(fout, "\n");
}

//eliminam un cuvant din arbore si returnam 1 daca nodul a devenit inutil
//si trebuie sters
int remove_word_from_Trie(Trie *node, char *word, int depth)
{
    if (node == NULL) {
        return 0;
    }
    //daca am ajuns la finalul cuvantului, eliminam terminatorul
    if (word[depth] == '\0') {
        node->child[26] = NULL;
    } else {
        int idx = word[depth] - 'a';
        if (remove_word_from_Trie(node->child[idx], word, depth + 1) == 1) {
            free(node->child[idx]);
            //taiem legatura
            node->child[idx] = NULL;
        }
    }
    //daca un nod nu mai este terminal pentru alt cuvant si nu mai are fisiere
    //atasate, atunci poate fi sters
    if (node->child[26] != NULL || node->File_list != NULL) {
        return 0;
    }
    //nu trebuie sa aiba nici alti copii
    int i;
    for (i = 0; i < 26; i++) {
        if (node->child[i] != NULL) {
            return 0;
        }
    }
    //poate fi sters
    return 1;
}

void ADD(Trie *root, char *id, int scor, int t, char word[][105],
        node_TDoubleLinkedList **head, FILE *fout)
{
    //verificam daca id-ul exista deja
    node_TDoubleLinkedList *curr = *head;
    while (curr != NULL) {
        if (strcmp(curr->ID, id) == 0) {
            fprintf(fout, "EXISTS\n");
            return;
        }
        curr = curr->next;
    }
    node_TDoubleLinkedList *file = create_and_add_file_to_the_list
                                    (head, id, scor);
    int i, j;
    for (i = 0; i < t; i++) {
        int found_copy = 0;
        //evitam inserarea in arbore de mai multe ori a aceluiasi cuvant
        for (j = 0; j < i; j++) {
            if (strcmp(word[i], word[j]) == 0) {
                found_copy = 1;
                break;
            }
        }
        if (found_copy == 0) {
            insert(root, word[i], file);
        }
    }
    fprintf(fout, "OK\n");
}

void DEL(char *id, Trie *root, node_TDoubleLinkedList **head, FILE *fout)
{
    node_TDoubleLinkedList *curr = *head;
    int found = 0;
    while (curr != NULL) {
        if (strcmp(curr->ID, id) == 0) {
            found = 1;
            break;
        }
        curr = curr->next;
    }
    if (found == 0) {
        fprintf(fout, "NOT FOUND\n");
        return;
    }
    //curatam din toata structura arborelui orice referinta la id
    remove_file_from_trie(root, id);
    //il scoatem din lista dublu inlantuita
    if (curr->prev != NULL) {
        curr->prev->next = curr->next;
    } else {
        *head = curr->next;
    }
    if (curr->next != NULL) {
        curr->next->prev = curr->prev;
    }
    free(curr);
    fprintf(fout, "OK\n");
}

void ADDKW(char *id, Trie *root, node_TDoubleLinkedList **head,
            char *word, FILE *fout)
{
    node_TDoubleLinkedList *curr = *head;
    int found = 0;
    while (curr != NULL) {
        if (strcmp(curr->ID, id) == 0) {
            found = 1;
            break;
        }
        curr = curr->next;
    }
    if (found == 0) {
        fprintf(fout, "NOT FOUND\n");
        return;
    }
    list_node *word_files = File_word_list(word, root);
    while (word_files != NULL) {
        //daca fisierul contine deja acest cuvant-cheie
        //operatia este reusita
        if (strcmp(word_files->file->ID, id) == 0) {
            fprintf(fout, "OK\n");
            return;
        } 
        word_files = word_files->next;
    }
    insert(root, word, curr);
    fprintf(fout, "OK\n");
}

//parcurgem in-ordine pentrua a avea cuvintele in ordine lexicografica
void PRINT(Trie *node, char *buffer, int depth, int *found, FILE *fout)
{
    if (node == NULL) {
        return;
    }
    //cand ajungem la un nod terminal inseamna ca am gasit un cuvant
    if (node->child[26] != NULL && node->File_list != NULL) {
        *found = 1;
        buffer[depth] = '\0';
        fprintf(fout, "%s ", buffer);
        list_node *list_word = node->File_list;
        //cate fisiere avem
        int cnt = 0; 
        list_node *curr = list_word;
        while(curr != NULL) {
            cnt++;
            curr = curr->next;
        }
        fprintf(fout, "%d", cnt);
        print_ids_in_order(list_word, fout);
    }
    int i;
    for(i = 0; i < 26; i++) {
        if (node->child[i] != NULL) {
            buffer[depth] = i + 'a';
            PRINT(node->child[i], buffer, depth + 1, found, fout);
        }
    }
}

void DELKW(char *id, Trie *root, node_TDoubleLinkedList **head,
            char *word, FILE *fout)
{
    node_TDoubleLinkedList *curr = *head;
    int found = 0;
    while (curr != NULL) {
        if (strcmp(curr->ID, id) == 0) {
            found = 1;
            break;
        }
        curr = curr->next;
    }
    if (found == 0) {
        fprintf(fout, "NOT FOUND\n");
        return;
    }
    list_node *word_files = File_word_list(word, root);
    found = 0;
    while (word_files != NULL) {
        if (strcmp(word_files->file->ID, id) == 0) {
            found = 1;
            break;
        } 
        word_files = word_files->next;
    }
    //daca perechea nu exista, returnam ok
    if (found == 0) {
        fprintf(fout, "OK\n");
        return;
    }
    //parcurgem pana ajungem la nodul terminal al cuvantului
    Trie *last_node = root;
    int i = 0;
    while (word[i] != '\0') {
        last_node = last_node->child[word[i] - 'a'];
        i++;
    }
    //stergem referinta fisierului din lista
    last_node->File_list = delete_ref(last_node->File_list, id);
    //daca era singurul fisier, stergem ramura moarta a cuvantului
    if (last_node->File_list == NULL) {
        remove_word_from_Trie(root, word, 0);
    }
    fprintf(fout, "OK\n");
}

void FIND(Trie *root, char *word, FILE *fout)
{
    list_node *list_word = File_word_list(word, root);
    if (list_word != NULL) {
        int count = 0;
        list_node *curr = list_word;
        while (curr != NULL) {
            count++;
            curr = curr->next;
        }
        fprintf(fout, "%d", count);
        print_ids_in_order(list_word, fout);
    } else {
        fprintf(fout, "EMPTY\n");
    }
}

void TOPK(Trie *root, char *word, int k, FILE *fout)
{
    list_node *word_list = File_word_list(word, root);
    if (word_list == NULL) {
        fprintf(fout, "EMPTY\n");
        return;
    }
    list_node *curr = word_list;
    int count = 0;
    while (curr!= NULL) {
        count++;
        curr = curr->next;
    }
    MaxHeap *h = init_heap(count);
    curr = word_list;
    while (curr != NULL) {
        insert_heap(h, curr->file);
        curr = curr->next;
    }
    //calculam minimul dintre nr de fisiere cerute si nr de fisiere existente
    if (count < k) {
        k = count;
    }
    fprintf(fout, "%d", k);
    int i;
    //luam exact primele k elemente
    for (i = 0; i < k; i++) {
        node_TDoubleLinkedList *file = extract_max(h);
        fprintf(fout, " %s", file->ID);
    }
    fprintf(fout, "\n");
    if (h == NULL) {
        return;
    }
    //curatam memoria heap-ului
    if (h->elem != NULL) {
        free(h->elem);
    }
    free(h);
}

void PREFIX(char *prefix, Trie *root, FILE *fout)
{
    list_node *new_list = File_prefix_list(prefix, root);
    if (new_list == NULL) {
        fprintf(fout, "EMPTY\n");
    } else {
        int count = 0;
        list_node *curr = new_list;
        while (curr != NULL) {
            count++;
            curr = curr->next;
        }
        fprintf(fout, "%d", count);
        print_ids_in_order(new_list, fout);
    }
}

int main()
{
    FILE *fin = fopen("indexare.in", "r");
    FILE *fout = fopen("indexare.out", "w");
    int n;
    fscanf(fin, "%d", &n);
    int i, j;
    char word[1000][105];
    Trie *root = init();
    node_TDoubleLinkedList *head = NULL;
    for (i = 0; i < n; i++) {
        char op[20];
        fscanf(fin, "%s", op);
        if (strcmp(op, "ADD") == 0) {
            char id[50];
            fscanf(fin, "%s", id);
            int scor;
            fscanf(fin, "%d", &scor);
            int t;
            fscanf(fin, "%d", &t);
            for (j = 0; j < t; j++) {
                fscanf(fin, "%s", word[j]);
            }
            ADD(root, id, scor, t, word, &head, fout);
        } else if (strcmp(op, "DEL") == 0) {
            char id[50];
            fscanf(fin, "%s", id);
            DEL(id, root, &head, fout);
        } else if (strcmp(op, "ADDKW") == 0) {
            char id[50];
            char word[100];
            fscanf(fin, "%s%s", id, word);
            ADDKW(id, root, &head, word, fout);
        } else if (strcmp(op, "DELKW") == 0) {
            char id[50];
            char word[100];
            fscanf(fin, "%s%s", id, word);
            DELKW(id, root, &head, word, fout);
        } else if (strcmp(op, "FIND") == 0) {
            char word[100];
            fscanf(fin, "%s", word);
            FIND(root, word, fout);
        } else if (strcmp(op, "TOPK") == 0) {
            char word[100];
            int k;
            fscanf(fin, "%s%d", word, &k);
            TOPK(root, word, k, fout);
        } else if (strcmp(op, "PRINT") == 0) {
            char buffer[1000];
            int found = 0;
            PRINT(root, buffer, 0, &found, fout);
            if (found == 0) {
                fprintf(fout, "EMPTY\n");
            }
        } else if (strcmp(op, "PREFIX") == 0) {
            char prefix[100];
            fscanf(fin, "%s", prefix);
            PREFIX(prefix, root, fout);
        }
    }

    fclose(fin);
    fclose(fout);

    return 0;
}