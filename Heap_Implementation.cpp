#include <bits/stdc++.h>
using namespace std;

//Max heap Implementation
class heap
{
	public:
	vector<int> arr;
	
	void insert(int val)
	{
		arr.push_back(val);
		// size++;
		int idx=arr.size()-1;
		
		while(idx>0)
		{
			int parent=((idx-1)/2);
			
			if(arr[parent]<arr[idx])
			{
				swap(arr[parent],arr[idx]);
				idx=parent;
			}
			else {
				return;
			}
		}
	}
	
	void heapify(int idx)
	{
		int n=arr.size();
		int largest=idx;
		int left=2*idx+1;
		int right=2*idx+2;
		
		if(left<n && arr[idx]<arr[left])
		{
			largest=left;
		}
		if(right<n && arr[idx]<arr[right])
		{
			largest=right;
		}
		
		if(largest!=idx)
		{
			swap(arr[idx],arr[largest]);
			heapify(largest);
		}
		else return;
	}
	
	void deleteFromHeap()
	{
		if(arr.size()==0){
			cout<<"Nothing to delete!"<<endl;
			return;
		}
		
		int size=arr.size()-1;
		arr[0]=arr[size];
		arr.erase(arr.begin()+size);
	
	
		heapify(0);
		// int i=0;
		// while(i<arr.size())
		// {
			// int leftChild=2*i+1;
			// int rightChild=2*i+2;
			// int idx=-1;
// 			
// 			
			// if(leftChild<arr.size() && arr[leftChild]>arr[i])
			// {
				// idx=leftChild;
			// }
// 			
			// if(rightChild<arr.size() && arr[rightChild]>arr[leftChild])
			// {
				// idx=rightChild;
			// }
// 				
			// if(idx!=-1)
			// {
				// swap(arr[i],arr[idx]);
				// i=idx;
			// }
			// else return;
		// }
	}
	
	void print()
	{
		for(auto it:arr)
		{
			cout<<it<<" ";
		}
		cout<<endl;
	}
};



void heapSort(vector<int> &arr, int n)
{
	int sz=n-1;
	while(sz>0)
	{
		swap(arr[0],arr[sz]);
		sz--;
		
		heapify(arr,sz,0);
	}
}

int32_t main()
{
  ios::sync_with_stdio(false);
  cin.tie(0);
  cout.tie(0);

  heap h;
  h.insert(15);
  h.insert(55);
  h.insert(73);
  h.insert(12);
  h.insert(10);
  h.insert(60);
  
  h.print();
  h.deleteFromHeap();
  h.print();
  h.deleteFromHeap();
  h.print(); 
  h.insert(100); 
  h.print(); 
  
  // vector<int> v={54,53,55,52,50};
//   
//   
  // cout<<"After heapify......"<<endl;
  // for(auto it:v)
  // {
  	// cout<<it<<" ";
  // }
//   
  // cout<<endl;
  
  //HeapSort
  // heapSort(v,5);
  // cout<<"After Sorting......"<<endl;
  // for(auto it:v)
  // {
  	// cout<<it<<" ";
  // }
  
  return 0;
}
