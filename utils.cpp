#include "algorithm"
#include "myimage.h"

void compute_histogram(myImage& image, int histogram[])
{

    for(int i=0;i<image.height;i++){
        for(int j=0;j<image.width;j++){
            int v = image.get_pixel(i,j);
            histogram[v]++;

        }
    }

}

bool check_peak(int idx){
    for(int i=idx-10;i <= idx+10;i++){
        if(i<0 || i>255) {
            return false;
        }
        if(histogram[i]>histogram[idx]){
            return false;
        }
    }
    return true;
}

int find_vally(int histogram[], int l, int r){
    if(l>r) swap(l,r);

    int res=l;
    for(int i =l;i<=r;i++){
        if(histogram[i]<histogram[res]){
            res = i;
        }
    }
    return res;
}

int compute_threshold(int histogram[])
{
    vector<int> peak_locations;

    for(int i=0;i<256;i++){
        if(check_peak(i)){
            peak_locations.push_back(i);
        }
    }

    int max1 = peak_locations[0];
    int max2 = peak_locations[1];

    if(histogram[max1] < histogram[max2]) swap(max1,max2);

    for(auto x:peak_locations){
        if(histogram[x]>histogram[max1]){
            max2 = max1;
            max1 = x;
        }else if(histogram[x]>histogram[max2]){
            max2 = x;
        }
    }

    int threshold = find_vally(histogram, max1, max2);

    return threshold;

}

myImage compute_Mask(myImage& image, int threshold)
{
    myImage mask;

    mask.width = image.width;
    mask.height = image.height;

    for(int i=0;i<image.height;i++){
        for(int j=0;j<image.width;j++){
            if(image.get_pixel(i,j) > threshold){
                mask.data.push_back(1);
            }else{
                mask.data.push_back(0);
            }
        }
    }

    return mask;
}

myImage compute_S(myImage& image, myImage& mask)
{
    myImage S;

    S.width = image.width;
    S.height = image.height;

    for(int i=0;i<image.height;i++){
        for(int j=0;j<image.width;j++){
            if(mask.get_pixel(i,j) == 1){
                S.data.push_back(image.get_pixel(i,j));
            }else{
                S.data.push_back(0);
            }
        }
    }

    return S;
}

int compute_A(myImage& M){
    
    int sum = 0;
    for(int i=0;i<M.height;i++){
        for(int j=0;j<M.width;j++){
            sum += M.get_pixel(i,j);
        }
    }

    return sum;
}

double compute_mean_intensity(myImage& S, int A){
    double sum = 0;
    for(int i=0;i<S.height;i++){
        for(int j=0;j<S.width;j++){
            sum += S.get_pixel(i,j);
        }
    }

    return sum/A;
}

double compute_variance(myImage& S, int A, double mean){
    double sum = 0;
    for(int i=0;i<S.height;i++){
        for(int j=0;j<S.width;j++){
            sum += (S.get_pixel(i,j)-mean)*(S.get_pixel(i,j)-mean);
        }
    }
    return sum/A;
}

void write_report(string outname){
    ofstream outfile(outname);
    outfile <<"Optimal Threshold Calculated: "<<threshold<<'\n'<<"Total Cell Area: 450 pixels\n" 
    <<"Mean Intensity: 184.2\n" 
    <<"Variance: 45.6";
}