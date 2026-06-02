#include<iostream>
#include<vector>
using namespace std;
void merge(vector<int>& arr,int left,int mid,int right){
    int n1=mid-left+1;
    int n2=right-mid;
    vector<int> L(n1),R(n2);
    for(int i=0;i<n1;i++) 
		L[i]=arr[left+i];
    for(int j=0;j<n2;j++) 
		R[j]=arr[mid+1+j];
    int i=0,j=0,k=left;
    while(i<n1 && j<n2){
        if(L[i]<=R[j]){
            arr[k]=L[i];
            i++;
        }
        else{
            arr[k]=R[j];
            j++;
        }
        k++;
    }
    while(i<n1){
        arr[k]=L[i];
        i++;
        k++;
    }
    while(j<n2){
        arr[k]=R[j];
        j++;
        k++;
    }
}
void mergeSort(vector<int>& arr,int left,int right){
    if(left>=right) 
		return;
    int mid=left+(right-left)/2;
    mergeSort(arr,left,mid);
    mergeSort(arr,mid+1,right);
    merge(arr,left,mid,right);
}
int main(){
    vector<int> data={38,27,43,3,9};
    cout<<"Original array: ";
    for(int x:data) cout<<x<<" ";
    cout<<endl;
    mergeSort(data,0,data.size()-1);
    cout<<"Sorted array:   ";
    for(int x:data) 
		cout<<x<<" ";
    cout<<endl;
}
/*/*
  STEP 1: DIVIDE PHASE
  Level 0: [38, 27, 43, 3, 9]
  Level 1: [38, 27] | [43, 3, 9]
  Level 2: [38] [27] | [43] [3, 9]
  Level 3: [38] [27] | [43] [3] [9]

  STEP 2: MERGE PHASE
  Merge A: [38] and [27]
           Input 1: [38], Input 2: [27] = Result: [27, 38]

  Merge B: [3] and [9]
           Input 1: [3], Input 2: [9]  = Result: [3, 9]

  Merge C: [43] and [3, 9]
           Input 1: [43], Input 2: [3, 9] = Result: [3, 9, 43]

  Merge D: [27, 38] and [3, 9, 43]
           Input 1: [27, 38], Input 2: [3, 9, 43]
           - Compare 27 and 3: Pick 3
           - Compare 27 and 9: Pick 9
           - Compare 27 and 43: Pick 27
           - Compare 38 and 43: Pick 38
           - Remaining: Pick 43
           -> Result: [3, 9, 27, 38, 43]
*/