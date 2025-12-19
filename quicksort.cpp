#include <vector>
#include <iostream>
using namespace std;
//分治法, partion利用pivot 划分左边小于他的,右边大于他的
//再将左右部分分别排序
int partition(vector<int>& nums, int left, int right){
    int pivot = nums[left];
    while(left<right){
        while(left<right&&nums[right]>=pivot) right --;
        nums[left] = nums[right];
        for(int i=0;i<nums.size();i++){
        cout<<nums[i]<<" ";
        }
        cout << endl;
        while(left <right&&nums[left]<=pivot) left++;
        nums[right] = nums[left];
        for(int i=0;i<nums.size();i++){
        cout<<nums[i]<<" ";
        }
        cout << endl;

    }
    nums[left] = pivot;
    for(int i=0;i<nums.size();i++){
        cout<<nums[i]<<" ";
    }
    cout << endl;

    return left;                                       
}
void quickSort(vector<int>& nums,int left, int right){
    if(left>=right) return;
    int p = partition(nums, left, right);
    quickSort(nums, left, p-1);
    quickSort(nums, p+1, right);
}

int main(){
    vector<int> nums = {6,7,5,3,4};
    quickSort(nums, 0, nums.size()-1);
    for(int i=0;i<nums.size();i++){
        cout<<nums[i]<<" ";
    }
    return 0;

}