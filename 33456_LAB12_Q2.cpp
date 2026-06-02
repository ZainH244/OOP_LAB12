#include<iostream>
#include<vector>
#include<algorithm>
#include<numeric>
#include<random>
using namespace std;
long long comparisonCount=0;
void merge(vector<int>& arr,int left,int mid,int right){
    int n1=mid-left+1;
    int n2=right-mid;
    vector<int> L(n1),R(n2);
    for(int i=0;i<n1;i++) L[i]=arr[left+i];
    for(int j=0;j<n2;j++) R[j]=arr[mid+1+j];
    int i=0,j=0,k=left;
    while(i<n1 && j<n2){
        comparisonCount++;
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
		i++; k++; 
	}
    while(j<n2){ 
		arr[k]=R[j]; 
		j++; k++; 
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
void testSort(string label,vector<int> arr){
    comparisonCount=0;
    mergeSort(arr,0,arr.size()-1);
    cout<<label<<" Comparison Count: "<<comparisonCount<<endl;
}

int main(){
    int n=16;
    vector<int> sortedArr(n);
    iota(sortedArr.begin(),sortedArr.end(),1);
    vector<int> reverseArr=sortedArr;
    reverse(reverseArr.begin(),reverseArr.end());
    vector<int> randomArr=sortedArr;
    shuffle(randomArr.begin(),randomArr.end(),mt19937{random_device{}()});
    cout<<"Testing Merge Sort for n = "<<n<<endl;
    testSort("Already-sorted",sortedArr);
    testSort("Reverse-sorted",reverseArr);
    testSort("Random array  ",randomArr);
}