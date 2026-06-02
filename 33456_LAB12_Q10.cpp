#include<iostream>
#include<vector>
#include<algorithm>
#include<chrono>
#include<iomanip>
#include<numeric>
#include<random>
using namespace std;
using namespace std::chrono;
void selection_sort(vector<int>& arr){
    int n=arr.size();

    for(int i=0;i<n-1;i++){
        int min_idx=i;

        for(int j=i+1;j<n;j++){
            if(arr[j]<arr[min_idx]) min_idx=j;
        }

        swap(arr[i],arr[min_idx]);
    }
}
void insertion_sort(vector<int>& arr){
    int n=arr.size();

    for(int i=1;i<n;i++){
        int key=arr[i];
        int j=i-1;

        while(j>=0 && arr[j]>key){
            arr[j+1]=arr[j];
            j--;
        }

        arr[j+1]=key;
    }
}
void merge(vector<int>& arr,int l,int m,int r){
    int n1=m-l+1,n2=r-m;

    vector<int> left_v(n1),right_v(n2);

    for(int i=0;i<n1;i++) left_v[i]=arr[l+i];
    for(int j=0;j<n2;j++) right_v[j]=arr[m+1+j];
    int i=0,j=0,k=l;
    while(i<n1 && j<n2){
        if(left_v[i]<=right_v[j]) arr[k++]=left_v[i++];
        else arr[k++]=right_v[j++];
    }

    while(i<n1) arr[k++]=left_v[i++];
    while(j<n2) arr[k++]=right_v[j++];
}
void merge_sort(vector<int>& arr,int l,int r){
    if(l<r){
        int m=l+(r-l)/2;
        merge_sort(arr,l,m);
        merge_sort(arr,m+1,r);
        merge(arr,l,m,r);
    }
}
int partition(vector<int>& arr,int low,int high){
    int pivot=arr[high];
    int i=low-1;

    for(int j=low;j<high;j++){
        if(arr[j]<pivot){
            swap(arr[++i],arr[j]);
        }
    }

    swap(arr[i+1],arr[high]);
    return i+1;
}
void quick_sort(vector<int>& arr,int low,int high){
    if(low<high){
        int pi=partition(arr,low,high);
        quick_sort(arr,low,pi-1);
        quick_sort(arr,pi+1,high);
    }
}
double get_time(void (*sort_func)(vector<int>&),vector<int> data){
    auto start=high_resolution_clock::now();
    sort_func(data);
    auto end=high_resolution_clock::now();

    return duration<double,milli>(end-start).count();
}
void merge_sort_wrapper(vector<int>& v){ merge_sort(v,0,v.size()-1); }
void quick_sort_wrapper(vector<int>& v){ quick_sort(v,0,v.size()-1); }
int main(){
    vector<int> sizes={100,1000,10000};
    mt19937 rng(42);

    cout<<left<<setw(10)<<"N"
        <<setw(15)<<"Selection"
        <<setw(15)<<"Insertion"
        <<setw(15)<<"Merge"
        <<setw(15)<<"Quick"<<endl;
    cout<<string(70,'-')<<endl;
    for(int n:sizes){
        vector<int> data(n);
        iota(data.begin(),data.end(),1);
        shuffle(data.begin(),data.end(),rng);
        cout<<left<<setw(10)<<n
            <<setw(15)<<get_time(selection_sort,data)
            <<setw(15)<<get_time(insertion_sort,data)
            <<setw(15)<<get_time(merge_sort_wrapper,data)
            <<setw(15)<<get_time(quick_sort_wrapper,data)
            <<endl;
    }

    return 0;
}