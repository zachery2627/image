class myImage{
    int width, height;
    vector<int> data;

    int get_pixel(int i, int j){
        return data[i*width+j];
    }

    void set_pixel(int i, int j, int value){
        data[i*width+j] = value;
    }
};