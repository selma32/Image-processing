#include"Image_Class.h"
#include<string>
#include<iostream>
#include<algorithm>
using namespace std;

void savingImage(Image Image,string fileName);
Image filter1(Image image);
Image filter2 (Image image);
Image filter3(Image image);
Image filter4(Image image1 , Image image2);
Image filter5_Horizontal(Image image);
Image filter5_Vertical (Image image);
Image filter6(Image image);
Image filter7(Image image);
Image filter8(Image image, unsigned int x, unsigned int y,int width,int height);
Image filter9(Image image);
Image filter10(Image image);
Image filter11(Image image);
Image filter12(Image image);
Image filter13(Image image);
Image filter14(Image image);
Image filter15(Image image);

unsigned int middle = 128;

int main(){

    cout<<"Welcome to project Baby Photoshop\n";
    cout<<"Load the image (Write the name of the file with extention): ";

    string fileName;
    getline(cin,fileName);

    try{
        Image image (fileName);
        int choice = 0;
        bool saving;
        
        do{
            cout<<"..................................\n";
            cout<<"....Choose from the following:....\n";
            cout<<"0.Load a new image\n";
            cout<<"1.Grayscale conversion\n";
            cout<<"2.Black and white filter\n";
            cout<<"3.Invert image filter\n";
            cout<<"4.Merge images\n";
            cout<<"5.Flip image\n";
            cout<<"6.Rotate image\n";
            cout<<"7.Change brightness by 50%\n"; 
            cout<<"8.Croping image\n";
            cout<<"9.Add frame\n";
            cout<<"10.Edges detection\n";
            cout<<"11.Resizing image\n";
            cout<<"12.Blur image\n";
            cout<<"13.Natural sunlight\n";
            cout<<"14.Oil painting\n";
            cout<<"15.Old TV\n";
            cout<<"16.Save the image\n";
            cout<<"17.Exit\n";
            cout<<"..................................\n";
            cout<<"Enter your choice: ";

            cin>>choice;

            string fileName2;
            Image image2;
            
            switch (choice){
            case 0:
                cout<<"Would you like to save the current image before loading a new one?\n"<<"0:No   1:Yes\n";
                cin>>saving;
                while (!(cin >> saving) || (saving != 0 && saving != 1)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input! Please enter 0 or 1: ";
                }
                if (saving){
                    savingImage(image,fileName);
                }
                cout<<"Load the new image (Write the name of the file): ";
                cin>>fileName;
                image.loadNewImage(fileName);
                break;
            case 1:
                image=filter1(image);
                break;
            case 2:
                image= filter2(image);
                break;
            case 3:
                image=filter3(image);
                break;
            case 4:
                cout<<"Load another image to merge with the current one: ";
                cin>>fileName2;
                image2.loadNewImage(fileName2);
                image=filter4(image,image2);
                break;
            case 5:
                cout <<"Two types of flip\n0:Horizontal flip  1:Vertical flip\n";
                cin >> saving;
                if(saving){
                    image=filter5_Horizontal(image);
                    }
                else if(!saving){
                    image= filter5_Vertical(image);
                    }
                else{
                    cout<<"Invalid input\n";
                }
                break;
            case 6:
                image=filter6(image);
                break;
            case 7:
                image=filter7(image);
                break;
            case 9:
                image=filter9(image);
                break;
            case 8:
                cout << "Enter starting X coordinate:"; int x; cin >> x;
                cout << "Enter starting Y coordinate:"; int y; cin >> y;
                cout << "Enter crop width: "; int w; cin >> w;
                cout << "Enter crop height:"; int h; cin >>h;
                if(x>0 && y >0 &&  x + w < image.width && y + h < image.height) {
                    image = filter8(image, x, y,w,h);
                }
                else{
                    cout<<"Invalid input\n";
                }
                break;
            case 10:
                image=filter10(image);
                break;
            case 11:
                image=filter11(image);
                break;
            case 12:
                image=filter12(image);
                break;
            case 13:
                image=filter13(image);
                break;
             case 14:
                image=filter14(image);
                break;
            case 15:
                image=filter15(image);
                break;
            case 16:
                savingImage(image,fileName);
                cout<<"Image saved!";
                break;
            case 17:
                cout<<"Would you like to save the current image before you exit?\n"<<"0:No   1:Yes\n";
                cin>>saving;
                while (!(cin >> saving) || (saving != 0 && saving != 1)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input! Please enter 0 or 1: ";
                }
                if (saving==1){
                    savingImage(image,fileName);
                }
                cout<<"Exit program!\n"<<"Have a nice day!\n";
                break;
            default: 
                cout<<"Invalid input\n";
                break;
            }

        }while (choice!=17);
    }

    catch (invalid_argument const& e) {
        cout << e.what() << "\n";
    }

    return 0;
}


void savingImage(Image image, string fileName){

    cout<<"0:Save in the same file   1:save in a new file\n";
    bool savingFile;

    cin >> savingFile;

    while (cin.fail() || (savingFile != 0 && savingFile != 1)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid input! Please enter 0 or 1: ";
        cin >> savingFile;
    }

    if (savingFile==1){
        cout<<"Enter the new file name: ";
        string newfileName;
        cin>>newfileName;
        try {
            image.saveImage(newfileName);
        }
        catch (invalid_argument const& e) {
            cout << e.what() << "\n";
        }
    }

    else if (savingFile==0){
        image.saveImage(fileName);
    }
}

Image filter1(Image image){
    for (int i = 0; i < image.width; i++){
        for (int j = 0; j < image.height; j++){

            unsigned int avg=0;

            for (int k = 0; k < 3; k++){
                avg+= image(i,j,k);
            }
            avg/=3;

            for (int k = 0; k < 3; k++){
                image(i,j,k)=avg;
            }

        }
    }
    cout<<"Filter applied!\n";

    return image;
}

Image filter2 (Image image) {
    for (int i=0; i < image.width; ++i) {
        for (int j =0; j < image.height; ++j) {

            unsigned char R = image(i,j,0);
            unsigned char G = image(i,j,1);
            unsigned char B = image(i,j,2);

            unsigned int gray = static_cast<unsigned int>(0.299 * R + 0.587 * G + 0.114 * B);

            unsigned int bw;
            if (gray >= middle)
                bw = 255;
            else bw = 0;

            image(i,j,0) = bw;
            image(i,j,1) =bw;
            image(i,j,2) = bw;


        }
    }
    cout<<"Filter applied!\n";

    return image;
}

Image filter3(Image image){
    for (int i=0; i<image.width;++i) {
        for (int j=0;j<image.height;++j) {
            for (int k=0;k<image.channels;++k) {
                image(i,j,k)=255-image(i,j,k);
            }
        }
    }
    cout<<"Filter applied!\n";
    
    return image;
}

Image resizeForfilter4(Image pic , int newWidth, int newHeight){
    Image result(newWidth,newHeight);

    for (int i = 0; i < newWidth; i++){
        for (int j = 0; j < newHeight; j++){
            int width = round((float)i * pic.width / newWidth);
            int height = round((float)j * pic.height / newHeight);

            for (int k = 0; k < 3; k++){
                result(i,j,k)=pic(width,height,k);
            }

        }
    }

    return result;
}
Image filter4(Image image1 , Image image2){

    bool saving;
    cout<<"Two types of merge\n0: Only merge the common area  1: Resize then merge\n";
    cin>>saving;
    if (saving==0){
        int width = (image1.width<image2.width)? image1.width : image2.width;
        int height = (image1.height<image2.height)? image1.height : image2.height;
        Image merged(width,height);

        for (int i = 0; i < width ; i++){
            for (int j = 0; j < height ; j++){

                for (int k = 0; k < 3; k++){
                    merged(i,j,k)=(image1(i,j,k)+image2(i,j,k))/2;
                }

            }
        }
        cout<<"Filter applied!\n";
        return merged;

    }else if (saving==1){
        
        int width = (image1.width>image2.width)? image1.width : image2.width;
        int height = (image1.height>image2.height)? image1.height : image2.height;
        Image merged(width,height);

        image1 = resizeForfilter4(image1,width,height);
        image2 = resizeForfilter4(image2,width,height);

        for (int i = 0; i < merged.width ; i++){
            for (int j = 0; j < merged.height ; j++){

                for (int k = 0; k < 3; k++){
                    merged(i,j,k)=(image1(i,j,k)+image2(i,j,k))/2;
                }

            }
        }
        cout<<"Filter applied!\n";
        return merged;

    }else{
        cout<<"Invalid choice, return original image";
        return image1;
    }

}

Image filter5_Horizontal(Image image){
    for (int i =0; i < image.width/2; i++) {
        for (int j =0; j < image.height; j++) {
            int opp_Pixel = image.width - 1 - i;

            unsigned char R = image(i,j,0);
            unsigned char G = image(i,j,1);
            unsigned char B = image(i,j,2);

            image(i,j,0) = image(opp_Pixel, j ,0);
            image(i,j,1) = image(opp_Pixel, j ,1);
            image(i,j,2) = image(opp_Pixel, j ,2);

            image(opp_Pixel, j ,0) =R;
            image(opp_Pixel, j ,1) =G;
            image(opp_Pixel, j ,2) =B;
        }
    }
    cout << "Filter applied\n";

    return image;
}
Image filter5_Vertical(Image image) {
    for (int i =0; i < image.width; i++) {
        for (int j =0; j < image.height/2; j++) {
            int opp_Pixel = image.height - 1 - j;

            unsigned char R = image(i,j,0);
            unsigned char G = image(i,j,1);
            unsigned char B = image(i,j,2);

            image(i,j,0) = image(i, opp_Pixel ,0);
            image(i,j,1) = image(i, opp_Pixel ,1);
            image(i,j,2) = image(i, opp_Pixel ,2);

            image(i, opp_Pixel ,0) =R;
            image(i, opp_Pixel ,1) =G;
            image(i, opp_Pixel ,2) =B;
        }
    }
    cout << "Filter applied\n";

    return image;
}

Image filter6(Image image){
    cout<<"Do you want to rotate 90,180 or 270 degrees?\n";
    int x;
    cin>>x;
    Image rotated;

    if(x==90){
       rotated=Image(image.height,image.width);
       for(int i=0;i<image.width;++i){
          for(int j=0;j<image.height;++j){
             for(int k=0;k<3;++k){
              rotated(image.height-1-j,i,k)= image(i, j, k);

             }
          }
       }
    }
    else if(x==180){
       rotated=Image(image.width,image.height);
       for(int i=0;i<image.width;++i){
          for(int j=0;j<image.height;++j){
             for(int k=0;k<3;++k){
                rotated(image.width-1-i,image.height-1-j,k)=image(i,j,k);
             }
          }
       }
    }
    else if(x==270){
       rotated=Image(image.height,image.width);
       for(int i=0;i<image.width;++i){
          for(int j=0;j<image.height;++j){
             for(int k=0;k<3;++k){
                rotated(j,image.width-1-i,k)=image(i,j,k);
             }
          }
       }
    }else{
        cout<<"Invalid rotation choice, returning original image.\n";
        return image;
    }
    cout<<"filter applied\n";
    return rotated;
}

Image filter7(Image image){
    bool saving;
    cout<<"0:Lighten by 50%  1:Darken by 50%\n";
    cin>>saving;
    
    if (saving==0){
        for (int i = 0 ; i < image.width; i++){
            for (int j = 0 ; j < image.height; j++){

                for (int k = 0; k < 3; k++){
                    int newPixel = round(image(i, j, k) * 1.5);
                    newPixel = clamp(newPixel, 0, 255);
                    image(i,j,k) = newPixel;
                }   
                
            }
        }
        cout<<"Filter applied!\n";
        return image;
        
    }else if (saving==1){
        for (int i = 0 ; i < image.width; i++){
            for (int j = 0 ; j < image.height; j++){

                for (int k = 0; k < 3; k++){
                    int newPixel = round(image(i, j, k) * 0.5);
                    newPixel = clamp(newPixel, 0, 255);
                    image(i,j,k) = newPixel;
                }   
                
            }
        }
        cout<<"Filter applied!\n";
        return image;
        
    }else{
        cout<<"Invalid choice, return original image";
        return image;
    }

}

Image filter8(Image image, unsigned int x, unsigned int y, int width, int height){
    Image image8(width,height);
    for (int i = 0; i < image8.width; i++){
        for (int j = 0; j< image8.height; j++) {

            image8(i,j,0) = image(x+i,y+j,0);
            image8(i,j,1) = image(x+i,y+j,1);
            image8(i,j,2) = image(x+i,y+j,2);
        }
    }
    cout<<"filter applied\n";
    return image8;
}

Image filter9(Image image) {
   cout << "Choose frame mood:\n" << "0.Simple   1.Decorated\n";
    int option; cin >> option;

    Image frame1(image.width + 30, image.height + 30);


    for (int i = 0; i < frame1.width; ++i) {
        for (int j = 0; j < frame1.height; ++j) {
            frame1(i, j, 0) = 0;
            frame1(i, j, 1) = 0;
            frame1(i, j, 2) = 255;
        }
    }

    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            for (int k = 0; k < 3; ++k)
                frame1(i + 15, j + 15, k) = image(i, j, k);
        }
    }
    if (option == 0)
        return frame1;

    Image frame2(frame1.width + 20, frame1.height + 20);

    for (int i = 0; i < frame2.width; ++i) {
        for (int j = 0; j < frame2.height; ++j) {
            frame2(i, j, 0) = 255;
            frame2(i, j, 1) = 215;
            frame2(i, j, 2) = 0;
        }
    }

    for (int i = 0; i < frame1.width; ++i) {
        for (int j = 0; j < frame1.height; ++j) {
            for (int k = 0; k < 3; ++k)
                frame2(i + 10, j + 10, k) = frame1(i, j, k);
        }
    }

    cout << "Filter applied\n";
    return frame2;
}

Image filter10(Image image){
    Image theEdges(image.width,image.height);
    int threshold=150;

    for (int i = 0; i < image.width-1; i++){
        for (int j = 0; j < image.height-1; j++){

            int diff=0;

            for (int k = 0; k < 3; k++){
                diff+=abs(image(i,j,k)-image(i+1,j,k));
                diff+=abs(image(i,j,k)-image(i,j+1,k));
            }

            if (diff > threshold){
                theEdges(i,j,0)=theEdges(i,j,1)=theEdges(i,j,2)=0;
            }else{
                theEdges(i,j,0)=theEdges(i,j,1)=theEdges(i,j,2)=255;
            }
            
        }
    }
    cout<<"Filter applied!\n";
    return theEdges;
}

Image filter11ver0(const Image& image, float ratio) {
    if (ratio <= 0.0f || image.width == 0 || image.height == 0)
        return image;

    unsigned int newW = static_cast<unsigned int>(image.width  * ratio);
    unsigned int newH = static_cast<unsigned int>(image.height * ratio);

    Image image11(newW, newH);

    float scaleW = static_cast<float>(image.width)  / newW;
    float scaleH = static_cast<float>(image.height) / newH;

    for (unsigned int y = 0; y < newH; ++y) {
        for (unsigned int x = 0; x < newW; ++x) {

            int oldW = static_cast<int>(round((x + 0.5f) * scaleW - 0.5f));
            int oldH = static_cast<int>(round((y + 0.5f) * scaleH - 0.5f));
            if (oldW < 0) oldW = 0;
            if (oldW >= static_cast<int>(image.width))  oldW = image.width  - 1;
            if (oldH < 0) oldH = 0;
            if (oldH >= static_cast<int>(image.height)) oldH = image.height - 1;

            for (int k = 0; k < 3; ++k)
                image11(x, y, k) = image(oldW, oldH, k);
        }
    }

    return image11;
}
Image filter11ver1(const Image& image, unsigned int newW, unsigned int newH) {
    if (newW == 0 || newH == 0 || image.width == 0 || image.height == 0)
        return image;

    Image image11(newW, newH);

    float scaleW = static_cast<float>(image.width) / newW;
    float scaleH = static_cast<float>(image.height) / newH;


    for (unsigned int y = 0; y < newH; ++y) {
        for (unsigned int x = 0; x < newW; ++x) {

            int oldW = static_cast<int>(round((x + 0.5f) * scaleW - 0.5f));
            int oldH = static_cast<int>(round((y + 0.5f) * scaleH - 0.5f));


            if (oldW < 0) oldW = 0;
            if (oldW >= static_cast<int>(image.width)) oldW = image.width - 1;
            if (oldH < 0) oldH = 0;
            if (oldH >= static_cast<int>(image.height)) oldH = image.height - 1;


            for (int k = 0; k < 3; ++k)
                image11(x, y, k) = image(oldW, oldH, k);
        }
    }

    return image11;
}
Image filter11(Image image) {
    Image image11;
    int choice;
    cout << "Enter resizing mood:\n" << "0.Scale ratio  1.New dimensions\n";
    cin >> choice;

    if (choice == 0) {
        float ratio; cout << "Enter scale ratio:"; cin >> ratio;
        image11 = filter11ver0(image,ratio);
        cout<<"Filter applied!\n";
    }
    else if (choice == 1) {
        int newW,newH;
        cout << "Enter new width and height: "; cin >> newW >> newH;
        image11 = filter11ver1(image,newW,newH);
        cout<<"Filter applied!\n";
    }
    else{
        cout<<"Invalid input\n";
    }
    return image11;
}

Image filter12(Image image) {
    Image blur1(image.width, image.height);
    Image blur2 = image;

    for (int m=0;m<60;++m) {
        for (int i=1;i<image.width-1;++i) {
            for (int j=1;j<image.height-1;++j) {
                for (int k=0; k<3;++k) {
                    float sum =
                        blur2(i-1,j-1,k) +
                        blur2(i,  j-1,k) +
                        blur2(i+1,j-1,k) +
                        blur2(i-1,j,  k) +
                        blur2(i,  j,  k) +
                        blur2(i+1,j,  k) +
                        blur2(i-1,j+1,k) +
                        blur2(i,  j+1,k) +
                        blur2(i+1,j+1,k);

                    blur1(i,j,k)=sum/9.0;
                }
            }
        }

        for (int i=1; i<image.width-1; ++i) {
            for (int j = 1; j < image.height - 1; ++j) {
                for (int k = 0; k<3;++k) {
                    blur2(i,j,k) = blur1(i,j,k);
                }
            }
        }
    }
    cout<<"filter applied\n";
    return blur2;
}

Image filter13(Image image){
    for (int i = 0; i < image.width; i++){
        for (int j = 0; j < image.height; j++){

            for (int k = 0; k < 2; k++){
                int newPixel = round(image(i, j, k)*1.4) ;
                newPixel = clamp(newPixel, 0, 255);
                image(i,j,k) = newPixel;
            }   
            
        }
    }
    cout<<"Filter applied!\n";
    return image;
}

Image filter14(Image image) {
    Image image14(image.width, image.height);
    int radius = 4;
     int intensityLvl = 25;
    for (int i=0; i < image.width; i++) {
        for (int j=0; j < image.height; j++) {

            int sumR[25] ={0},sumG[25] = {0},sumB[25] = {0}, count[25] ={0};
            for (int x = -radius; x <= radius; x++) {
                for (int y = -radius; y<= radius; y++) {
                    int newI = x + i, newJ = y +j;
                    if (newI >=0 && newI < image.width && newJ >=0 && newJ < image.height) {
                       int R = image(newI,newJ,0);
                       int G = image(newI,newJ,1);
                       int B = image(newI,newJ,2);
                        int intensity = ((R+G+B) /3 * intensityLvl)/255;
                        intensity = min(max(intensity,0),intensityLvl-1);
                        count[intensity]++;
                        sumR[intensity] += R;
                        sumG[intensity] += G;
                        sumB[intensity] += B;
                    }
                }
            }
                int mxInd = 0;
                int mxCount = 0;
                for(int k =0; k < intensityLvl; k++){
                    if (count[k] > mxCount) {
                        mxCount = count[k];
                        mxInd = k;
                    }
                }
            if (mxCount > 0) {
                image14(i, j, 0) = sumR[mxInd] / mxCount;
                image14(i, j, 1) = sumG[mxInd] / mxCount;
                image14(i, j, 2) = sumB[mxInd] / mxCount;
            }
        }
    }
    cout<<"filter applied\n";
    return image14;
}

Image filter15(Image image) {
    for (int i=0;i<image.width;++i) {
        for (int j=0;j<image.height;++j) {
            for (int k=0;k<3;++k) {
                int val=image(i,j,k)*0.8;
                if ((i,j,k)%2==0)val+=5;
                else val-=5;
                if (val<0)val=0;
                if (val>255)val=255;
                image(i,j,k)=val;
            }
        }
    }
    for (int i=0;i<image.width;++i) {
        for (int j=0;j<image.height;++j) {
            for (int k=0;k<3;++k) {
                if (j%2==0) {
                    image(i,j,k)= image(i,j,k)/2;
                }

            }
        }
    }
    cout<<"filter applied\n";
    return image;
}
