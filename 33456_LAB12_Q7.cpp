#include<iostream>
#include<vector>
#include<string>
using namespace std;
template<typename T,typename Compare>
void merge(vector<T>& arr,int left,int mid,int right,Compare cmp){
    int n1=mid-left+1;
    int n2=right-mid;
    vector<T> l_vec,r_vec;
    for(int i=0;i<n1;i++) 
		l_vec.push_back(arr[left+i]);
    for(int j=0;j<n2;j++)
		 r_vec.push_back(arr[mid+1+j]);
    int i=0,j=0,k=left;
    while(i<n1 && j<n2){
        if(cmp(l_vec[i],r_vec[j])){
            arr[k++]=l_vec[i++];
        }
        else{
            arr[k++]=r_vec[j++];
        }
    }

    while(i<n1) arr[k++]=l_vec[i++];
    while(j<n2) arr[k++]=r_vec[j++];
}
template<typename T,typename Compare>
void merge_sort(vector<T>& arr,int left,int right,Compare cmp){
    if(left>=right) return;
    int mid=left+(right-left)/2;
    merge_sort(arr,left,mid,cmp);
    merge_sort(arr,mid+1,right,cmp);
    merge(arr,left,mid,right,cmp);
}
int main(){
    vector<int> nums={10,2,58,31,4};
    merge_sort(nums,0,nums.size()-1,[](int a,int b){
        return a>b;
    });
    vector<string> fruits={"apple","kiwi","banana","pear"};
    merge_sort(fruits,0,fruits.size()-1,[](const string& a,const string& b){
        return a.length()<b.length();
    });
    vector<pair<int,string>> items={{2,"zebra"},{1,"apple"},{2,"ant"}};
    merge_sort(items,0,items.size()-1,[](const auto& a,const auto& b){
        if(a.first!=b.first) return a.first<b.first;
        return a.second<b.second;
    });
    cout<<"Ints Descending: ";
    for(int x:nums) 
		cout<<x<<" ";
    cout<<"\nStrings by Length: ";
    for(const auto& s:fruits) 
		cout<<s<<" ";
    cout<<"\nPairs (Key/Alpha): ";
    for(const auto& p:items) cout<<"("<<p.first<<", "<<p.second<<") ";
    cout<<endl;

}