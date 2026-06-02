#include<iostream>
#include<vector>
#include<algorithm>
#include<numeric>
#include<random>
using namespace std;
long long comparisons=0;
void insertion_sort(vector<int>& arr,int low,int high){
    for(int i=low+1;i<=high;i++){
        int key=arr[i];
        int j=i-1;

        while(j>=low){
            comparisons++;
            if(arr[j]>key){
                arr[j+1]=arr[j];
                j--;
            }
            else break;
        }
        arr[j+1]=key;
    }
}
int get_median_of_three(vector<int>& arr,int low,int high){
    int mid=low+(high-low)/2;

    if(arr[low]>arr[mid]) swap(arr[low],arr[mid]);
    if(arr[low]>arr[high]) swap(arr[low],arr[high]);
    if(arr[mid]>arr[high]) swap(arr[mid],arr[high]);
    swap(arr[mid],arr[high]);
    return arr[high];
}
int partition(vector<int>& arr,int low,int high){
    int pivot=get_median_of_three(arr,low,high);
    int i=low-1;

    for(int j=low;j<high;j++){
        comparisons++;
        if(arr[j]<=pivot){
            i++;
            swap(arr[i],arr[j]);
        }
    }
    swap(arr[i+1],arr[high]);
    return i+1;
}
void hybrid_sort(vector<int>& arr,int low,int high,int k){
    if(low<high){

        if((high-low+1)<=k){
            insertion_sort(arr,low,high);
            return;
        }
        int pi=partition(arr,low,high);
        hybrid_sort(arr,low,pi-1,k);
        hybrid_sort(arr,pi+1,high,k);
    }
}
void run_test(int n,int k){
    vector<int> data(n);
    iota(data.begin(),data.end(),1);
    shuffle(data.begin(),data.end(),mt19937{1337});

    comparisons=0;
    hybrid_sort(data,0,n-1,k);

    cout<<"N="<<n<<", k="<<k<<" , Comparisons: "<<comparisons<<endl;
}
int main(){
    vector<int> ns={50,200,1000};
    vector<int> ks={5,10,20};
    for(int n:ns){
        cout<< Testing for n = "<<n<<endl;
        for(int k:ks){
            run_test(n,k);
        }
        cout<<endl;
    }
}