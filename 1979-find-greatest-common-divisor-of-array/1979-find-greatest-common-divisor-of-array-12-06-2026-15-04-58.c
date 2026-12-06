int findGCD(int* nums, int numsSize) {
    int max=0,min=9999;
    for(int i=0;i<numsSize;i++){
        if(nums[i]>max){
            max=nums[i];
        }
        if(nums[i]<min){
            min=nums[i];
        }
    }
    while (max != 0) {
        int temp = max;
        max = min % max;
        min = temp;
    }
    return min;
    
}
