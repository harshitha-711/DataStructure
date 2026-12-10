
#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *prev, *next;
};

struct node *head = NULL;

void create(int n) {
    struct node *newnode, *temp;

    for(int i = 0; i < n; i++) {
        newnode = malloc(sizeof(struct node));

        scanf("%d", &newnode->data);
        newnode->prev = NULL;
        newnode->next = NULL;

        if(head == NULL)
            head = newnode;
        else {
            temp = head;
            while(temp->next != NULL)
                temp = temp->next;

            temp->next = newnode;
            newnode->prev = temp;
        }
    }
}

int sorted() {
    struct node *temp = head;

    while(temp->next != NULL) {
        if(temp->data > temp->next->data)
            return 0;
        temp = temp->next;
    }
    return 1;
}

int minPairRemoval() {
    struct node *cur, *nxt, *temp;
    int sum, min, count = 0;

    while(!sorted()) {
        cur = head;
        min = cur->data + cur->next->data;

        // Find minimum adjacent pair
        while(cur->next != NULL) {
            sum = cur->data + cur->next->data;

            if(sum <= min) {
                min = sum;
                temp = cur;
            }

            cur = cur->next;
        }

        // Merge the pair
        cur = temp;
        nxt = cur->next;

        cur->data = cur->data + nxt->data;
        cur->next = nxt->next;

        if(nxt->next != NULL)
            nxt->next->prev = cur;

        free(nxt);
        count++;
    }

    return count;
}

int main() {
    int n, ans;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter elements: ");
    create(n);

    ans = minPairRemoval();

    printf("Minimum pair removal steps = %d", ans);

    return 0;
}

