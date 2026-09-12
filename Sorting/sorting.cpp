#include <iostream>
#include <vector>
using namespace std;


//BUBBLE SORT

void b_sort(int arr[], int n){
    for(int i=0; i<n-1; i++){
        for (int j=0; j<n-1-i; j++){
            if(arr[j]>arr[j+1]){
                int temp=arr[j];
                arr[j]=arr[j+1];
                arr[j+1]=temp;
            }
        }
    }
}

void r_bsort(vector<int> &arr, int high){
    if (high>=1){
        for (int i=0; i<high-1; i++){
            if (arr[i]>arr[i+1]){
                int temp=arr[i]; arr[i]=arr[i+1]; arr[i+1]=temp;
            }
        }
        high-=1;
        r_bsort(arr, high);
    }
}


//INSERTION SORT

void i_sort(vector<int>& arr){
    int n=arr.size();
    for(int i=1; i<n; i++){
        int j;
        int a = arr[i];
        for(j=i-1; j>=0 && arr[j]>a; j--){
            arr[j+1]=arr[j];
        }
        arr[j+1]=a;
    }
}

vector<int> ri_sort(vector<int>& arr, int start=1){
    if(arr.size() <= 1 || start >= arr.size()) return arr;
    int j=start-1;
    int key=arr[start];
    while(j>=0 && arr[j]>key){
        arr[j+1]=arr[j--];
    }
    arr[j+1]=key;
    return ri_sort(arr, start+1);
}

//Using swapping to insert element to its right place, less efficient than the other
void i_sort2(int arr[], int n){
    for (int i=1; i<n; i++){
        for (int j=i; j>0; j--){                
            if(arr[j]<arr[j-1]){
                int temp=arr[j-1];
                arr[j-1]=arr[j];
                arr[j]=temp;
            }
        }
    }
}


//SELECTION SORT

void s_sort(int arr[], int n){
    for(int i=0; i<n-1; i++){
        int min=i;
        for (int j=i+1; j<n; j++){
            if(arr[min]>arr[j]) min=j;
        }
        int temp= arr[min];
        arr[min]=arr[i];
        arr[i]=temp;
    }
}


//MERGE SORT

void merge(int arr[], int low, int mid, int high){
    int i=low, l=0, r=0;
    while(i<(high)){
        if (l+low<mid){
            if(arr[l+low]>arr[r+mid]){
                int temp=arr[r+mid];
                arr[r+mid]=arr[l+low];
                arr[l+low]=temp;
                r+=1;
            }
            else{
                l+=1;
            }
        }
        else{
            break;
        }
        i++;
        //cout<<"HIII"<<endl;
    }
}

void m_sort(int arr[], int low, int high){
    int mid=(low+high)/2;
    if(mid==low){
        return;
    }
    m_sort(arr, low, mid);
    m_sort(arr, mid, high);
}


//MAIN

int main(){
    int n=7;
    //cin >> n;
    vector<int> arr1={21,4,2,15,56,7,89};
    vector<int> a=ri_sort(arr1);
    for (int i=0; i<n; i++){
        cout << a[i]<< " ";
    }
        return 0;

}