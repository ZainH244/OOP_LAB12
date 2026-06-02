#include<iostream>
#include<vector>
#include<string>
#include<algorithm>
using namespace std;
struct student{
    string name;
    double gpa;
    int year;
};
template<typename compare>
void merge(vector<student>& arr,int l,int m,int r,compare cmp){
    int n1=m-l+1,n2=r-m;
    vector<student> left_v(n1),right_v(n2);
    for(int i=0;i<n1;i++) left_v[i]=arr[l+i];
    for(int j=0;j<n2;j++) right_v[j]=arr[m+1+j];
    int i=0,j=0,k=l;
    while(i<n1 && j<n2){
        if(cmp(left_v[i],right_v[j])) arr[k++]=left_v[i++];
        else arr[k++]=right_v[j++];
    }
    while(i<n1) arr[k++]=left_v[i++];
    while(j<n2) arr[k++]=right_v[j++];
}
template<typename compare>
void merge_sort(vector<student>& arr,int l,int r,compare cmp){
    if(l>=r) return;
    int m=l+(r-l)/2;
    merge_sort(arr,l,m,cmp);
    merge_sort(arr,m+1,r,cmp);
    merge(arr,l,m,r,cmp);
}
template<typename compare>
int partition(vector<student>& arr,int low,int high,compare cmp){
    student pivot=arr[high];
    int i=low-1;
    for(int j=low;j<high;j++){
        if(cmp(arr[j],pivot)){
            i++;
            swap(arr[i],arr[j]);
        }
    }

    swap(arr[i+1],arr[high]);
    return i+1;
}
template<typename compare>
void quick_sort(vector<student>& arr,int low,int high,compare cmp){
    if(low<high){
        int pi=partition(arr,low,high,cmp);
        quick_sort(arr,low,pi-1,cmp);
        quick_sort(arr,pi+1,high,cmp);
    }
}
void print_students(const string& title,const vector<student>& arr){
    for(const auto& s:arr)
        cout<<s.name<<" , GPA: "<<s.gpa<<" , Year: "<<s.year<<endl;
}
int main(){
    vector<student> original={
        {"Zain",3.9,2026},
        {"Sawabi",3.9,2026},
        {"Khalid",3.5,2025},
        {"kanibawa",3.8,2025}
    };
    auto gpa_desc=[](const student& a,const student& b){
        return a.gpa>=b.gpa;
    };
    auto year_gpa=[](const student& a,const student& b){
        if(a.year!=b.year) return a.year<b.year;
        return a.gpa>=b.gpa;
    };
    auto name_asc=[](const student& a,const student& b){
        return a.name<=b.name;
    };
    vector<student> m_data=original;
    merge_sort(m_data,0,m_data.size()-1,gpa_desc);
    print_students("Merge Sort (GPA Descending - Stable Check)",m_data);
    vector<student> q_data=original;
    quick_sort(q_data,0,q_data.size()-1,gpa_desc);
    print_students("Quick Sort (GPA Descending - Stability Might Fail)",q_data);
}