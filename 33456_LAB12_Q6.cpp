#include<iostream>
#include<vector>
#include<string>
#include<numeric>
#include<algorithm>
#include<random>
using namespace std;
long long m_comps=0;
long long q_comps=0;
void merge_count(vector<int>& arr,int l,int m,int r){
    int n1=m-l+1,n2=r-m;
    vector<int> left_vec(n1),right_vec(n2);
    for(int i=0;i<n1;i++) 
		left_vec[i]=arr[l+i];
    for(int j=0;j<n2;j++) 
		right_vec[j]=arr[m+1+j];
    int i=0,j=0,k=l;
    while(i<n1 && j<n2){
        m_comps++;
        if(left_vec[i]<=right_vec[j]) 
			arr[k++]=left_vec[i++];
        else 
			arr[k++]=right_vec[j++];
    }

    while(i<n1) 
		arr[k++]=left_vec[i++];
    while(j<n2) 
		arr[k++]=right_vec[j++];
}
void merge_sort_count(vector<int>& arr,int l,int r){
    if(l>=r) return;
    int m=l+(r-l)/2;
    merge_sort_count(arr,l,m);
    merge_sort_count(arr,m+1,r);
    merge_count(arr,l,m,r);
}
int partition_count(vector<int>& arr,int low,int high){
    int pivot=arr[high];
    int i=low-1;
    for(int j=low;j<high;j++){
        q_comps++;
        if(arr[j]<=pivot){
            i++;
            swap(arr[i],arr[j]);
        }
    }
    swap(arr[i+1],arr[high]);
    return i+1;
}
void quick_sort_count(vector<int>& arr,int low,int high){
    if(low<high){
        int pi=partition_count(arr,low,high);
        quick_sort_count(arr,low,pi-1);
        quick_sort_count(arr,pi+1,high);
    }
}
void run(){
    int n=15;
    vector<int> sorted_v(n),reversed_v(n),random_v(n);
    iota(sorted_v.begin(),sorted_v.end(),1);
    reversed_v=sorted_v;
    reverse(reversed_v.begin(),reversed_v.end());
    random_v=sorted_v;
    shuffle(random_v.begin(),random_v.end(),mt19937{random_device{}()});
    auto run_test=[&](string label,vector<int> data){
        m_comps=0;
        q_comps=0;
        vector<int> q_data=data;
        merge_sort_count(data,0,n-1);
        quick_sort_count(q_data,0,n-1);
        cout<<label<<"\t|"<<m_comps<<"\t\t\t| "<<q_comps<<endl;
    };
    cout<<"Input Merge Sort Comps Quick Sort Comps"<<endl;
    run_test("Sorted",sorted_v);
    run_test("Reversed",reversed_v);
    run_test("Random",random_v);
}
int main() {
    run();
}