#include <iostream>     //io
#include <vector>       //vectors
#include <algorithm>    //sort(used to sort vector)
#include <unordered_set>
#include <unordered_map>
using namespace std;


struct ListNode{
    int val; 
    ListNode *next;
    ListNode *child;

    ListNode(){
        val=0; next=nullptr; child=nullptr;
    }
    ListNode(int d): val(d), next(nullptr), child(nullptr){}
    ListNode(int d, ListNode* nxt): val(d), next(nxt), child(nullptr){}
};
struct DLLN{
public:
int val;
DLLN *next;
DLLN *back;

DLLN(int a){
    val=a; next=nullptr; back=nullptr;
}
};
struct Node{ 
    int val;
    Node* next;
    Node* random;

    Node(int val_){
        val = val_;
        next = nullptr;
        random = nullptr;
    }
};


void printList(ListNode* head){
    ListNode* temp=head;
    while(temp){
        cout<<temp->val<<" ";
        temp=temp->next;
    }
}
void printList(DLLN* head){
    DLLN* temp=head;
    while(temp){
        cout<<temp->val<<" ";
        temp=temp->next;
    }
}
void printFlattenedList(ListNode* head) {
    while (head != nullptr) {
        cout << head->val << " -> ";
        head = head->child; 
    }
    cout << "NULL\n";
}


class SolutionLL{
public:

ListNode* convertArr2LL(vector<int> arr){
    if(arr.empty()) return nullptr;
    ListNode *head= new ListNode(arr[0], nullptr);
    ListNode* prev=head;
    for(int i=1; i<arr.size(); ++i){
        ListNode *temp= new ListNode(arr[i], nullptr);
        prev->next=temp;
        prev=temp;

    }
    return head;
}

ListNode* insert_at_head(ListNode* head, int x){
    ListNode *new_head = new ListNode(x, head);
    return new_head;
}

ListNode* delete_head(ListNode* head){
    if(head==nullptr) return head;
    ListNode *new_head= head->next;
    delete head;
    return new_head;
}

ListNode* delete_tail(ListNode * head) {
    if (head == nullptr || head->next == NULL) {
        delete head;
        return nullptr;
    }
    ListNode* temp = head;
    while (temp->next->next) {
        temp = temp->next;
    }

    delete temp->next;
    temp->next = nullptr;
    return head;
}

//O(n)
void deleteNode1(ListNode* node) {
    ListNode* temp = node;
    while (temp->next) {
        temp->val = temp->next->val;
        if(temp->next->next==nullptr){
            ListNode* ttemp=temp->next;
            temp->next=nullptr;
            delete ttemp;
            return;
        } 
        temp = temp->next;
    }
}
//O(1)
void deleteNode(ListNode* node){
    ListNode* temp = node->next;
    node->val=temp->val;
    node->next=temp->next;
    delete temp;
}

int length_LL(ListNode* head){
    int ctr=0;
    ListNode* temp=head;
    while(temp){
        ctr++;
        temp=temp->next;
    }    
    return ctr;
}

bool search(ListNode* head, int target){
    ListNode* temp=head;
    while(temp){
        if(temp->val==target) return 1;
        temp=temp->next;
    }
    return 0;
}

//O(n/2)
ListNode* middleNode(ListNode* head) {
    ListNode* hare=head; ListNode* tortoise=head;
    while(hare && hare->next){
        tortoise=tortoise->next;
        hare=hare->next->next;
    }
    return tortoise;
}

ListNode* reverseList(ListNode* head) {
    ListNode *prev=nullptr, *curr=head;
    //if(head->next==nullptr)return head;
    while(curr){
        ListNode *a=curr->next;
        curr->next=prev;
        prev=curr;
        curr=a;
    }
    return prev;
}

//O(N), O(N)
bool hasCycle1(ListNode *head) {
    if(head==nullptr || head->next==nullptr) return 0;
    unordered_set<ListNode*> seen;
    ListNode *curr=head;
    while(curr){
        if(seen.find(curr) != seen.end()) return 1;
        seen.insert(curr);
        curr=curr->next;
    }
    return 0;
}
//O(N), FLoyd's cycle detection algo(hare, tortoise)
bool hasCycle(ListNode *head){
    if(head==nullptr || head->next==nullptr) return false;
    ListNode *fast=head->next->next, *slow=head->next;
    while(fast!=nullptr && fast->next!=nullptr){
        if(fast==slow) return true;
        fast=fast->next->next;
        slow=slow->next;
    }
    return false;
}

ListNode* detectCycle1(ListNode* head) {
    if (head == nullptr || head->next == nullptr)
        return 0;
    unordered_set<ListNode*> seen;
    ListNode* curr = head;
    while (curr) {
        if (seen.find(curr) != seen.end())
            return curr;
        seen.insert(curr);
        curr = curr->next;
    }
    return nullptr;
}
ListNode* detectCycle(ListNode* head) {
    if(head==nullptr || head->next==nullptr) return nullptr;
    ListNode *fast = head, *slow = head;
    while (fast != nullptr && fast->next!=nullptr) {
        fast = fast->next->next;
        slow = slow->next;
        if (fast == slow) {
            slow = head;
            while (fast != slow) {
                fast = fast->next;
                slow = slow->next;
            }
            return fast;
        }
    }
    return nullptr;
}

int lenloop(ListNode* head){
    if(head==nullptr || head->next==nullptr) return 0;
    ListNode *slow=head, *fast=head;
    while(fast!=nullptr && fast->next!=nullptr){
        fast=fast->next->next; slow=slow->next;
        if(fast==slow){
            int count=1;
            slow=slow->next;
            while(slow!=fast){
                count++;
                slow=slow->next;
            }
            return count;
        }
    }
    return 0;
}

//O(n), O(n)
bool isPalindrome1(ListNode* head){
    ListNode* curr=head;
    vector<int> v;
    while(curr!=nullptr){
        v.push_back(curr->val);
        curr=curr->next;
    }
    int n=v.size();
    for(int i=0; i<n; ++i){
        if(v[i]==v[n-i-1]) continue;
        else return false;
    }
    return true;
}

ListNode* oddEvenList(ListNode* head) {
    if (head == nullptr || head->next == nullptr)
        return head;
    ListNode* lastodd = nullptr;
    ListNode *odd = head, *even = head->next, *ehead = even;
    while (odd->next && even->next) {
        lastodd = odd;
        odd->next = odd->next->next;
        odd = odd->next;
        even->next = even->next->next;
        even = even->next;
    }
    if(!odd) lastodd->next = ehead;
    else odd->next = ehead;
    return head;
}

ListNode* removeNthFromEnd1(ListNode* head, int n) {
    if(head==nullptr || head->next==nullptr) return nullptr;
    ListNode *h = head, *t = head;
    int l = 1;
    while (h && h->next) {
        l+=2;
        //t = t->next;
        h = h->next->next;
        if(h==nullptr) l--;
    }
    //cout<<l<<'\n';
    ListNode *curr = head, *prev = nullptr;
    int index = 0;
    cout<<l<<endl;
    //If we need to remove the head
    if(l-n==0){
        ListNode* newhead=head->next;
        delete head;
        return newhead;
    }
    else{ 
        while (index != l - n) {
            prev = curr;
            curr = curr->next;
            index++;
        }
        prev->next = curr->next;
        delete curr;
        return head;
    }
}

ListNode* deleteMiddle(ListNode* head) {
    if(head==nullptr || head->next==nullptr) return nullptr;
    ListNode *h = head, *t = head;
    ListNode* prev = nullptr;
    while (h && h->next) {
        h = h->next->next;
        prev = t;
        t = t->next;
    }
    prev->next = t->next;
    delete t;
    return head;
}

ListNode *getIntersectionNode1(ListNode *headA, ListNode *headB) {
    unordered_set<ListNode*> ss;
    ListNode *curr=headA;
    while(curr){
        ss.insert(curr);
        curr=curr->next;
    }
    ListNode *currB=headB;
    while(currB){
        if(ss.find(currB)!=ss.end()) return currB;
        currB=currB->next;
    }
    return nullptr;
}
ListNode *getIntersectionNode2(ListNode *headA, ListNode *headB){
    ListNode *pA=headA;
    int Alen=0, Blen=0;
    while(pA){
        Alen++;
        pA=pA->next;
    }
    for(ListNode *p=headB; p!=nullptr; p=p->next) Blen++;

    while(Alen>Blen){
        headA=headA->next; Alen--;
    }
    while(Alen<Blen){
        headB=headB->next; Blen--;
    }
    while(headA!=headB){
        headA=headA->next;
        headB=headB->next;
    }

    // ListNode *big=max(Blen, Alen) == Blen? headB: headA;
    // ListNode *small=headA==big? headB: headA;
    // int diff=max(Blen, Alen)-min(Blen, Alen);
    // while(diff){
    //     diff--;
    //     big=big->next;
    // }
    // while(big!=small){
    //     big=big->next;
    //     small=small->next;
    // }
    return headA;
}
ListNode *getIntersectionNode(ListNode *headA, ListNode *headB){
    ListNode *pa=headA, *pb=headB;
    while(pa!=pb){
        pa=pa == nullptr? headB: pa->next;
        pb=pb == nullptr? headA: pb->next;
    }
    return pa;
}

ListNode *add1(ListNode *head){
    if(!head) return head;
    //if(head->val==0) {head->val=1; return head;}
    ListNode *curr=head, *lastsafe=nullptr;
    while(curr->next){
        if(curr->val!=9 && curr->next->val==9) lastsafe=curr;
        curr=curr->next;
    }
    
    //Now curr is the last element

    if (curr->val<9){curr->val++; return head;}
    if(lastsafe==nullptr){
        ListNode *newhead= new ListNode(1, head);
        while(head){
            head->val=0;
            head=head->next;
        }
        return newhead;
    }
    else{
        lastsafe->val++; lastsafe=lastsafe->next;
        while(lastsafe){
            lastsafe->val=0;
            lastsafe=lastsafe->next;
        }
        return head;
    }

}
ListNode *addTwoNumbers1(ListNode *l1, ListNode *l2){
    if(!l1) return l2;
    else if(!l2) return l1;

    //Extra zero at the start(end)
    int carry=l1->val+l2->val>9? 1: 0;
    ListNode *head= new ListNode((l1->val+l2->val)%10);
    ListNode *suml=head, *newnode;
    l1=l1->next; l2=l2->next;
    //int carry=0;
    while(l1 && l2){
        int curr=l2->val+l1->val;
        if(curr+carry<9){
            newnode=new ListNode(curr+carry);
            carry=0;
        }
        else{
            //curr=curr%10;
            newnode= new ListNode((curr+carry)%10);
            carry=1;
        }

        suml->next=newnode; 
        suml=newnode;

        l1=l1->next; l2=l2->next;
    }

    while(l1){
        // cout<<"YEPP"<<" "<<carry<<endl;
        int curr=l1->val;
        if(curr+carry<=9){
            newnode=new ListNode(curr+carry);
            carry=0;
        }

        else{
            newnode=new ListNode((curr+carry)%10);
            carry=1;
        }
        suml->next=newnode;
        suml=newnode;
        l1=l1->next;
    }
    while(l2){
        int curr=l2->val;
        if(curr+carry<9){
            newnode=new ListNode(curr+carry);
            carry=0;
        }

        else{
            newnode=new ListNode((curr+carry)%10);
            carry=1;
        }
        suml->next=newnode;
        suml=newnode;
        l2=l2->next;
    }
    if(carry){
        newnode= new ListNode(1);
        suml->next=newnode;
        suml=newnode;
    }

    //ListNode* newhead=delete_head(head);
    return head;
}


ListNode* sortList1(ListNode* head) {
    ListNode *curr=head;
    vector<int> arr;
    for(curr; curr; curr=curr->next){
        arr.push_back(curr->val);
    }
    sort(arr.begin(), arr.end());
    curr=head;
    int i=0;
    for(curr; curr; curr=curr->next){
        curr->val=arr[i];
        i++;
    }
    return head;
}

ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
    ListNode *p1=list1, *p2=list2, *dummyhead= new ListNode(), *temp=dummyhead;
    // while(p1 || p2){
    //     if((!p2 && p1) || (p1 && p1->val <= p2->val)){
    //         temp->next=p1; temp=p1; p1=p1->next;
    //     }
    //     else{
    //         temp->next=p2; temp=p2; p2=p2->next;
    //     }
    // } 

    while(p1 && p2){
        if(p1->val <= p2->val){
            temp->next=p1; p1=p1->next;
        }
        else{
            temp->next=p2; p2=p2->next;
        }
        temp=temp->next;
    }
    temp->next=!p1? p2: p1;

    ListNode *head=dummyhead->next;
    delete dummyhead;
    return head;
}
ListNode* mergesort(ListNode* head){
    //return if only one (or zero) element(s)
    if(!head || !head->next) return head;
    
    ListNode* h=head, *t=head;
    while(h && h->next && h->next->next){       //also check the node after the next node so that mid ends up right before the mid otherwise
        h = h->next->next;
        t = t->next;
    }

    //separate the two parts of the linked list
    ListNode* list2=t->next;
    t->next=nullptr;

    ListNode* left = mergesort(head);
    ListNode* right = mergesort(list2);
    mergeTwoLists(left, right);
}


//end!=null 
ListNode* reverserange(ListNode* start_1, ListNode* end) {
    //
    ListNode *prev = end->next, *start = start_1->next;
    ListNode* curr = start; ListNode* stop=prev;
    while (curr && curr != stop) {
        cout<<"HEY"<<endl;
        ListNode* nxt = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nxt;
    }
    if (start_1)
        start_1->next = end;
    return start;
}
ListNode* reverseKGroup(ListNode* head, int k) {
    ListNode* dummy= new ListNode(0, head);
    ListNode* start1 = dummy;
    ListNode* i = head;
    int cnt = 0;
    while (i) { // increment i, start1
        cnt++;
        cout<<"HOWDY"<<endl;
        if (cnt == k) {
            start1 = reverserange(start1, i);
            cnt = 0;
            i = start1->next;
        }
        else{i=i->next;}
        
    }
    ListNode* newhead= dummy->next;
    delete dummy;
    return newhead;
}

ListNode* rotateRight1(ListNode* head, int k) {
    if(!head) return head;
    int cnt = 0;
    ListNode* curr = head;
    int l = 0;
    while (curr) {
        l++;
        curr = curr->next;
    }
    k = k < l ? k : k % l;
    if (k == 0)
        return head;

    ListNode* dummy = new ListNode(0, head);
    curr = dummy;
    while (cnt < l - k) {
        cnt++;
        // if(curr->next==nullptr) curr=head;
        curr = curr->next;
    }

    // cout<<curr->val<<endl;

    ListNode* newhead = curr->next;
    curr->next = nullptr;
    curr = newhead;
    // cout<<newhead->val;
    while (curr) {
        if (curr->next == nullptr) {
            curr->next = head;
            break;
        } else {
            curr = curr->next;
        }
        // cout<<cnt<<endl;
    }

    delete dummy;
    return newhead;
}

ListNode *flattenLinkedList(ListNode *head){
    if(head==nullptr || head->next==nullptr) return head;
    
    ListNode *nxt=head->next, *nxtnxt=nxt? nxt->next: nullptr;
    while(head && nxt){
        ListNode *p1=head, *p2=nxt, *dummyhead= new ListNode(), *temp=dummyhead;
        while(p1 && p2){
            if(p1->val <= p2->val){
                temp->child=p1; p1=p1->child;
            }
            else{
                temp->child=p2; p2=p2->child;
            }
            temp=temp->child;
        }
        temp->child=!p1? p2: p1;

        head=dummyhead->child;
        delete dummyhead;
        head->next=nxtnxt;
        nxt=nxtnxt;
        nxtnxt=nxt? nxt->next: nullptr;
    }
    return head;
}
ListNode *flattenLinkedList1(ListNode *head){
    if(head==nullptr || head->next==nullptr) return head;
    
    ListNode *nxt=head->next, *nxtnxt=nxt? nxt->next: nullptr;
    while(head && nxt){
        ListNode *p1=head, *p2=nxt, *dummyhead= new ListNode(), *temp=dummyhead;
        while(p1 && p2){
            if(p1->val <= p2->val){
                temp->child=p1; p1=p1->child;
            }
            else{
                temp->child=p2; p2=p2->child;
            }
            temp=temp->child;
        }
        temp->child=!p1? p2: p1;

        head=dummyhead->child;
        delete dummyhead;
        head->next=nxtnxt;
        nxt=nxtnxt;
        nxtnxt=nxt? nxt->next: nullptr;
    }
    return head;
}


ListNode *sort012(ListNode* head){
    ListNode *one = new ListNode(), *two = new ListNode(), *zero = new ListNode();
    ListNode *curr=head;
    ListNode *currzero=zero, *currone=one, *currtwo=two;
    while(curr){
        if(curr->val==0){
            currzero->next=curr;
            currzero=curr;
        }
        else if(curr->val==1){
            currone->next=curr;
            currone=curr;
        }
        else{
            currtwo->next=curr;
            currtwo=curr;
        }
        curr=curr->next;
    }
    ListNode *newhead=zero->next? zero->next: one->next? one->next: two->next;
    currzero->next=one->next? one->next: two->next;
    currone->next=two->next;
    currtwo->next=nullptr;

    delete zero; delete one; delete two;
    return newhead;
}

};

class SolutionDLL{
public:

DLLN* convertArr2DLL(vector<int> arr){
    if(arr.empty()) return nullptr;
    DLLN *head= new DLLN(arr[0]);
    DLLN *prev=head;
    for(int i=1; i<arr.size(); ++i){
        DLLN *temp= new DLLN(arr[i]);
        prev->next=temp;
        temp->back=prev;
        prev=temp;
    }
    return head;
}

DLLN* insertB4head(DLLN* head, int x){
    DLLN* temp= new DLLN(x);
    if(head==nullptr) return temp;
    temp->next=head;
    head->back=temp;
    return temp;
}

DLLN* insert_at_last(DLLN* head, int k){
    DLLN *newtail= new DLLN(k);
    if(head==nullptr) return newtail;
    DLLN* curr=head;
    while(curr!=nullptr && curr->next!=nullptr){
        curr=curr->next;
    }
    newtail->back=curr;
    curr->next=newtail;
    return head;
}

DLLN* delete_head(DLLN* head){
    if(head==nullptr || head->next==nullptr){
        delete head; return nullptr;
    }
    DLLN* newhead=head->next;
    newhead->back=nullptr;
    head->next=nullptr;
    delete head;
    return newhead;
}

DLLN* delete_tail(DLLN* head){
    if(head==nullptr || head->next==nullptr){
        delete head; return nullptr;
    }

    DLLN* curr=head;
    while(curr->next){
        curr=curr->next;
    }

    DLLN *newtail=curr->back;
    newtail->next=nullptr;
    curr->back=nullptr;
    delete curr;
    return newtail;
}

DLLN *reverseDLL(DLLN* head){
    if(head==nullptr || head->next==nullptr) return head;
    DLLN *curr=head;
    DLLN *temp=nullptr;
    while(curr->next!=nullptr){
        temp=curr->back;
        curr->back=curr->next;
        curr->next=temp;

        curr=curr->back;
    }
    return temp->back;
}

DLLN *delete_key(DLLN* head, int key){
    DLLN *i=head;
    while(i){
        if(i->val==key){
            DLLN *nextnode=i->next;
            DLLN *prevnode=i->back;
            DLLN *curr=i;
            if(prevnode){
               prevnode->next=nextnode; 
            }
            else{
                head=nextnode;
            }

            if(nextnode){
                nextnode->back=prevnode;
            }

            // i->back->next=i->next;
            // i->next->back=i->back;
            i=nextnode;
            delete curr;
        }
        else {i=i->next;}
    }
    return head;
}

DLLN *delete_duplicates(DLLN *head){
    DLLN *i=head;
    while(i && i->next){
        DLLN *nxt=i->next;
        if(i->val==nxt->val){
            DLLN* duplicate=nxt;

            i->next=nxt->next;
            if(nxt->next!=nullptr) nxt->next->back=i;
            delete duplicate;
        }
        else{
            i=i->next;
        }
    }
    return head;
}

vector<vector<int>> pairSum(DLLN *head, int target){
    if(head==nullptr || head->next==nullptr){
        return {};
    }
    
    DLLN *left=head;
    DLLN* right=left;
    vector<vector<int>> result;
    while(right && right->next){
        right=right->next;
    }
    while(left->val < right->val){
        int sum=left->val + right->val ;
        if(sum == target){
            result.push_back({left->val, right->val});
            left=left->next;
            right=right->back;
        }
        else if(sum<target){
            left=left->next;
        }
        else{ 
            right=right->back;
        }
    }
    return result;
}
};

class Solution{
public:

Node *copyRandomList(Node *head){
    Node *curr=head;
    unordered_map<Node*, Node*> m;
    while(curr){
        m[curr]=new Node(curr->val);
        curr=curr->next;
    }

    curr=head;
    while(curr){
        m[curr]->next=m[curr->next];
        m[curr]->random=m[curr->random];
        curr=curr->next;
    }

    return m[head];
}

};


int main(){
    SolutionLL sol;

    vector<int> v={1,2,2,2,1,2,1};
    ListNode * l=sol.convertArr2LL(v);
    l=sol.sort012(l);
    printList(l);
    //vector<int> v= {2,3,4,6,8};
    // Node *h= new Node(2);
    // Node *e2 = new Node(3);
    // Node *e3 = new Node(4);
    // Node *e4 = new Node(6);
    // Node *e5 = new Node(8);

    // h->next=e2; e2->next=e3; e3->next=e4;
    // e4->next=e5;

    // Node *head= sol.copyRandomList(h);
    // printList(head);

    // ListNode* head1 = new ListNode(5);
    // ListNode* head2 = new ListNode(10);
    // ListNode* head3 = new ListNode(19);
    // ListNode* head4 = new ListNode(28);

    // // Link them horizontally
    // head1->next = head2;
    // head2->next = head3;
    // head3->next = head4;

    // // Build child list for 5
    // head1->child = new ListNode(7);
    // head1->child->child = new ListNode(8);
    // head1->child->child->child = new ListNode(30);

    // // Build child list for 10
    // head2->child = new ListNode(20);

    // // Build child list for 19
    // head3->child = new ListNode(22);
    // head3->child->child = new ListNode(50);

    // // Build child list for 28
    // head4->child = new ListNode(35);
    // head4->child->child = new ListNode(40);

    // // 4. Call your function
    // ListNode* flattenedHead = sol.flattenLinkedList(head1);
    // printFlattenedList(flattenedHead);

    return 0;
}