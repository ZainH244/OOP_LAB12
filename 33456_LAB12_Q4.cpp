#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
/*
  MANUAL TRACE: Lomuto Partition
  Input Array: [8, 3, 7, 1, 5, 2, 4]
  Pivot: 4 (Index 6)
  Initial i = -1
  1. j = 0, arr[0] = 8: 8 > 4. No swap.
     Array: [8, 3, 7, 1, 5, 2, 4]

  2. j = 1, arr[1] = 3: 3 <= 4. i moves to 0. Swap arr[0] (8) and arr[1] (3).
     Array: [3, 8, 7, 1, 5, 2, 4]

  3. j = 2, arr[2] = 7: 7 > 4. No swap.
     Array: [3, 8, 7, 1, 5, 2, 4]

  4. j = 3, arr[3] = 1: 1 <= 4. i moves to 1. Swap arr[1] (8) and arr[3] (1).
     Array: [3, 1, 7, 8, 5, 2, 4]

  5. j = 4, arr[4] = 5: 5 > 4. No swap.
     Array: [3, 1, 7, 8, 5, 2, 4]

  6. j = 5, arr[5] = 2: 2 <= 4. i moves to 2. Swap arr[2] (7) and arr[5] (2).
     Array: [3, 1, 2, 8, 5, 7, 4]

  7. Final Step: Swap arr[i+1] (index 3, value 8) with Pivot (index 6, value 4).
     Array: [3, 1, 2, 4, 5, 7, 8]

  Final Position of Pivot 4: Index 3
*/

void printArray(const vector<int>& arr){
    for(int x:arr) 
		cout<<x<<" ";
    cout<<endl;
}
int partition(vector<int>& arr,int low,int high){
    int pivot=arr[high];
    int i=low-1;
    for(int j=low;j<high;j++){
        if(arr[j]<=pivot){
            i++;
            swap(arr[i],arr[j]);
            cout<<"Swap occurred (j="<<j<<"): ";
            printArray(arr);
        }
    }
    swap(arr[i+1],arr[high]);
    cout<<"Final pivot placement: ";
    printArray(arr);
    return i+1;
}
int main(){
    vector<int> arr={8,3,7,1,5,2,4};
    cout<<"Original: ";
    printArray(arr);
    int pIndex=partition(arr,0,arr.size()-1);
    cout<<"Pivot final index: "<<pIndex<<endl;
}