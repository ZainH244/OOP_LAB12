#include<iostream>
#include<vector>
#include<numeric>
#include<algorithm>
#include<random>
using namespace std;
long long comparisons=0;
/*
  MANUAL TRACE: Worst Case with Sorted Array [1, 2, 3, 4, 5]
  1. Pivot = 5. partition compares 1, 2, 3, 4 to 5. (4 comparisons)
     Result: [1, 2, 3, 4] | 5 | []
  2. Pivot = 4. partition compares 1, 2, 3 to 4. (3 comparisons)
     Result: [1, 2, 3] | 4 | []
  3. Total comparisons: 4 + 3 + 2 + 1 = 10.
  Formula: n(n-1)/2 -> 5(4)/2 = 10. Matches perfectly.
*/
int partition_last(vector<int>& arr,int low,int high){
    int pivot=arr[high];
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
int partition_random(vector<int>& arr,int low,int high){
    static mt19937 rng(1337);
    uniform_int_distribution<int> dist(low,high);
    int random_idx=dist(rng);
    swap(arr[random_idx],arr[high]);
    int pivot=arr[high];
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
void quick_sort(vector<int>& arr,int low,int high,bool use_random){
    if(low<high){
        int pi=use_random?partition_random(arr,low,high):partition_last(arr,low,high);
        quick_sort(arr,low,pi-1,use_random);
        quick_sort(arr,pi+1,high,use_random);
    }
}
int main(){
    int n=15;
    vector<int> sorted_arr(n);
    iota(sorted_arr.begin(),sorted_arr.end(),1);
    comparisons=0;
    vector<int> test_worst=sorted_arr;
    quick_sort(test_worst,0,n-1,false);
    cout<<"Worst Case (Last Pivot) Comparisons: "<<comparisons<<endl;
    cout<<"Theoretical n(n-1)/2 for n=15:        "<<(n*(n-1))/2<<endl;
    comparisons=0;
    vector<int> test_random=sorted_arr;
    quick_sort(test_random,0,n-1,true);
    cout<<"Random Pivot Comparisons:             "<<comparisons<<endl;

}