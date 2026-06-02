#include<iostream>
#include<vector>
#include<string>
using namespace std;
struct Card{
    int value;
    char suit;
};
void merge(vector<Card>& arr,int l,int m,int r){
    int n1=m-l+1,n2=r-m;
    vector<Card> L(n1),R(n2);
    for(int i=0;i<n1;i++) 
		L[i]=arr[l+i];
    for(int j=0;j<n2;j++) 
		R[j]=arr[m+1+j];
    int i=0,j=0,k=l;
    while(i<n1 && j<n2){
        if(L[i].value<=R[j].value){
            arr[k]=L[i++];
        }
        else{
            arr[k]=R[j++];
        }
        k++;
    }
    while(i<n1) 
		arr[k++]=L[i++];
    while(j<n2) 
		arr[k++]=R[j++];
}
void mergeSort(vector<Card>& arr,int l,int r){
    if(l>=r) 
		return;
    int m=l+(r-l)/2;
    mergeSort(arr,l,m);
    mergeSort(arr,m+1,r);
    merge(arr,l,m,r);
}
int partition(vector<Card>& arr,int low,int high){
    int pivot=arr[high].value;
    int i=low-1;
    for(int j=low;j<high;j++){
        if(arr[j].value<=pivot){
            i++;
            swap(arr[i],arr[j]);
        }
    }
    swap(arr[i+1],arr[high]);
    return i+1;
}
void quickSort(vector<Card>& arr,int low,int high){
    if(low<high){
        int pi=partition(arr,low,high);
        quickSort(arr,low,pi-1);
        quickSort(arr,pi+1,high);
    }
}
void printCards(const vector<Card>& arr){
    for(const auto& c:arr) cout<<"("<<c.value<<c.suit<<") ";
    cout<<endl;
}
int main(){
    vector<Card> input={{5,'H'},{3,'S'},{5,'D'}};
    vector<Card> mData=input;
    mergeSort(mData,0,mData.size()-1);
    cout<<"Merge Sort (Stable):   ";
    printCards(mData);
    vector<Card> qData=input;
    quickSort(qData,0,qData.size()-1);
    cout<<"Quick Sort (Lomuto):   ";
    printCards(qData);
}