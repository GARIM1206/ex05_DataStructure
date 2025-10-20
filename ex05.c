#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000
#define MAX_NUM 10000

// ----------------- 트리 노드 구조체 -----------------
typedef struct Node {
    int data;
    struct Node* left;
    struct Node* right;
    int height;
} Node;

// ----------------- 유틸 함수 -----------------
int max_int(int a, int b) {
    return (a > b) ? a : b;
}

int height(Node* n) {
    return n ? n->height : 0;
}

Node* create_node(int data) {
    Node* n = (Node*)malloc(sizeof(Node));
    n->data = data;
    n->left = n->right = NULL;
    n->height = 1;
    return n;
}

// ----------------- 회전 함수 (AVL) -----------------
int get_balance(Node* n) {
    return n ? height(n->left) - height(n->right) : 0;
}

Node* right_rotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max_int(height(y->left), height(y->right)) + 1;
    x->height = max_int(height(x->left), height(x->right)) + 1;

    return x;
}

Node* left_rotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max_int(height(x->left), height(x->right)) + 1;
    y->height = max_int(height(y->left), height(y->right)) + 1;

    return y;
}

// ----------------- 삽입 함수 -----------------
Node* insert_bst(Node* node, int data) {
    if (!node) return create_node(data);

    if (data < node->data)
        node->left = insert_bst(node->left, data);
    else
        node->right = insert_bst(node->right, data);

    return node;
}

Node* insert_avl(Node* node, int data) {
    if (!node) return create_node(data);

    if (data < node->data)
        node->left = insert_avl(node->left, data);
    else if (data > node->data)
        node->right = insert_avl(node->right, data);
    else
        return node;

    node->height = 1 + max_int(height(node->left), height(node->right));
    int balance = get_balance(node);

    if (balance > 1 && data < node->left->data)
        return right_rotate(node);
    if (balance < -1 && data > node->right->data)
        return left_rotate(node);
    if (balance > 1 && data > node->left->data) {
        node->left = left_rotate(node->left);
        return right_rotate(node);
    }
    if (balance < -1 && data < node->right->data) {
        node->right = right_rotate(node->right);
        return left_rotate(node);
    }

    return node;
}

// ----------------- 탐색 함수 -----------------
int search_array(int arr[], int key) {
    int count = 0;
    for (int i = 0; i < SIZE; i++) {
        count++;
        if (arr[i] == key) break;
    }
    return count;
}

int search_bst(Node* root, int key, int* count) {
    (*count)++;
    if (!root) return 0;
    if (key == root->data) return 1;
    else if (key < root->data)
        return search_bst(root->left, key, count);
    else
        return search_bst(root->right, key, count);
}

// ----------------- 데이터 생성 -----------------
void shuffle(int* array, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = array[i];
        array[i] = array[j];
        array[j] = tmp;
    }
}

void generate_random_unique(int arr[]) {
    int pool[MAX_NUM + 1];
    for (int i = 0; i <= MAX_NUM; i++) pool[i] = i;
    shuffle(pool, MAX_NUM + 1);
    for (int i = 0; i < SIZE; i++) arr[i] = pool[i];
}

void generate_random_queries(int arr[]) {
    for (int i = 0; i < SIZE; i++)
        arr[i] = rand() % (MAX_NUM + 1);
}

// ----------------- 테스트 실행 -----------------
void run_test(const char* label, int data[]) {
    int queries[SIZE];
    generate_random_queries(queries);

    // 배열, BST, AVL 초기화
    int array[SIZE];
    Node* bst = NULL, * avl = NULL;

    for (int i = 0; i < SIZE; i++) {
        array[i] = data[i];
        bst = insert_bst(bst, data[i]);
        avl = insert_avl(avl, data[i]);
    }

    int total_array = 0, total_bst = 0, total_avl = 0;

    for (int i = 0; i < SIZE; i++) {
        total_array += search_array(array, queries[i]);

        int count_bst = 0;
        search_bst(bst, queries[i], &count_bst);
        total_bst += count_bst;

        int count_avl = 0;
        search_bst(avl, queries[i], &count_avl);  // AVL도 같은 탐색 함수 사용
        total_avl += count_avl;
    }

    printf("%s:\n", label);
    printf("  Array: 평균 %.2f회 탐색\n", total_array / (float)SIZE);
    printf("  BST  : 평균 %.2f회 탐색\n", total_bst / (float)SIZE);
    printf("  AVL  : 평균 %.2f회 탐색\n", total_avl / (float)SIZE);
    printf("\n");
}

// ----------------- 메인 함수 -----------------
int main() {
    srand(time(NULL));

    int data1[SIZE], data2[SIZE], data3[SIZE], data4[SIZE];

    // (1) 무작위 중복 없는 값
    generate_random_unique(data1);

    // (2) 0~999 오름차순
    for (int i = 0; i < SIZE; i++) data2[i] = i;

    // (3) 999~0 내림차순
    for (int i = 0; i < SIZE; i++) data3[i] = SIZE - 1 - i;

    // (4) i * (i % 2 + 2)
    for (int i = 0; i < SIZE; i++) data4[i] = i * (i % 2 + 2);

    run_test("데이터 (1) - 무작위", data1);
    run_test("데이터 (2) - 오름차순", data2);
    run_test("데이터 (3) - 내림차순", data3);
    run_test("데이터 (4) - i * (i %% 2 + 2)", data4);

    return 0;
}
