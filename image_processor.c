/* Image processing using Array in c */

#include <stdio.h> 
#define SIDE 1000 // defining max height and width pixels

int image[SIDE][SIDE][3]; // height x width x color channels
int temp[SIDE][SIDE][3]; // temporary variable so that we don't loose the main variable

int height = 0;
int width = 0;
int max_color = 255;

void skip_comments(FILE *fp){
    int ch;
    while((ch = fgetc(fp)) != EOF){
        if(ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r'){
            continue;
        }
        if(ch == '#'){
            while((ch = fgetc(fp)) != EOF && ch != '\n' && ch != '\r');
        }
        else{
            ungetc(ch, fp);
            break;
        }
    }
}

// load_image function to take the file as an input and fill up the array
void load_image(char filename[]){
    FILE *fp = fopen(filename,"r");
    if(fp == NULL){
        printf("\nError loading the image file\n");
        return;
    }

    char p[3];
    fscanf(fp,"%2s",p);
    if(p[0] != 'P' || p[1] != '3'){
        printf("Wrong file format.");
        return;
    }
    
    skip_comments(fp);
    fscanf(fp,"%d\n",&width);
    skip_comments(fp);
    fscanf(fp,"%d\n",&height);
    skip_comments(fp);
    fscanf(fp,"%d\n",&max_color);
    
    if(width == 0 || height == 0 || width > SIDE || height > SIDE){
        printf("Error! Image out of dimensions limit.");
        width = 0;
        height = 0;
        fclose(fp);
        return;
    }

    for(int row = 0; row < height;row++){
        for(int col = 0;col < width;col++){
            fscanf(fp,"%d %d %d",&image[row][col][0],&image[row][col][1],&image[row][col][2]);
        }
    }
    printf("\nLoaded the image successfully");
    printf("Dimensions : %dx%d\nMax color : %d",height,width,max_color);
    fclose(fp);
}

// writing a file with the data stored in the array
void save_image(char filename[]){
    if(width == 0 ||  height == 0){
        printf("You don't have any image loaded.");
        return;
    }

    FILE *fp = fopen(filename,"w");
    fprintf(fp,"P3\n");
    fprintf(fp,"%d %d\n",width,height);
    fprintf(fp,"%d\n",max_color);

    for(int row = 0;row < height; row++){
        for(int col = 0; col < width; col++){
            fprintf(fp,"%d %d %d   ",image[row][col][0],image[row][col][1],image[row][col][2]);
        }
        fprintf(fp,"\n");
    }

    fclose(fp);
    printf("\nSaved the image successfully as %s",filename);
}

// crop_image function takes the starting point and the cropped height and width as the argument
void crop_image(int start_w, int start_h, int crop_w, int crop_h){
    if(start_w < 0 || start_h < 0 || crop_w <= 0 || crop_h <= 0 || (start_w + crop_w) > width || (start_h + crop_h) > height){
        printf("\n[ERROR] Invalid crop coordinates! Current bounds.\n");
        return;
    }

    for(int row = 0; row < crop_h; row++){
        for(int col = 0; col < crop_w; col++){
            for(int channel = 0; channel < 3; channel++){
                temp[row][col][channel] = image[start_h + row][start_w + col][channel];
            }
        }
    }

    width = crop_w;
    height = crop_h;

    for(int row = 0; row < height; row++){
        for(int col = 0; col < width; col++){
            for(int channel = 0; channel < 3; channel++){
                image[row][col][channel] = temp[row][col][channel];
            }
        }
    }

    printf("\nImage cropped to %dx%d starting from (%d, %d).\n", width, height, start_w, start_h);
}

void resize_image(int new_w, int new_h){
    if(new_w <= 0 || new_h <= 0 || new_w > SIDE || new_h > SIDE){
        printf("\nTarget dimensions must be between 1 and %d.\n", SIDE);
        return;
    }

    for(int row = 0; row < new_h; row++){
        for (int col = 0; col < new_w; col++) {
            int src_r = (row * height) / new_h;
            int src_c = (col * width) / new_w;
            for (int ch = 0; ch < 3; ch++) {
                temp[row][col][ch] = image[src_r][src_c][ch];
            }
        }
    }

    width = new_w;
    height = new_h;

    for (int row = 0; row < height; row++) {
        for (int col = 0; col < width; col++) {
            for (int ch = 0; ch < 3; ch++) {
                image[row][col][ch] = temp[row][col][ch];
            }
        }
    }

    printf("\n[SUCCESS] Resized image to %dx%d.\n", width, height);
}

void rotate_90_clockwise(){
    int new_w = height;
    int new_h = width;

    for (int row = 0; row < height; row++) {
        for (int col = 0; col < width; col++) {
            for (int channel = 0; channel < 3; channel++) {
                temp[col][height - 1 - row][channel] = image[row][col][channel];
            }
        }
    }

    width = new_w;
    height = new_h;

    for(int row = 0; row < height; row++){
        for(int col = 0; col < width; col++){
            for(int channel = 0; channel < 3; channel++){
                image[row][col][channel] = temp[row][col][channel];
            }
        }
    }

    printf("\nRotated 90 degrees clockwise. New dimensions: %dx%d\n", width, height);
}

// function to invert an image , either horizontally or vertically
void invert_image(int mode){
    for(int row = 0; row < height; row++){
        for(int col = 0; col < width; col++){
            for(int ch = 0; ch < 3; ch++){
                if(mode == 1){
                    temp[row][width - 1 - col][ch] = image[row][col][ch];
                } 
                else{
                    temp[height - 1 - row][col][ch] = image[row][col][ch];
                }
            }
        }
    }

    for(int row = 0; row < height; row++){
        for(int col = 0; col < width; col++){
            for(int ch = 0; ch < 3; ch++){
                image[row][col][ch] = temp[row][col][ch];
            }
        }
    }

    if(mode == 1){
        printf("\nSuccessfully flipped image horizontally.\n");
    }
    else{
        printf("\nSuccessfully flipped image vertically.\n");
    }
}

// function to invert the color of every pixel in the image (basically 255 - color channel intensity)
void invert_colors(){
    for(int row = 0; row < height; row++){
        for(int col = 0; col < width; col++){
            image[row][col][0] = max_color - image[row][col][0];
            image[row][col][1] = max_color - image[row][col][1];
            image[row][col][2] = max_color - image[row][col][2];
        }
    }
    printf("\nApplied Negative (Color Inversion) filter.\n");
}


// integer approximation: (30*R + 59*G + 11*B) / 100 
void apply_grayscale(){
    for(int row = 0; row < height; row++){
        for(int col = 0; col < width; col++){
            int gray = (30 * image[row][col][0] + 59 * image[row][col][1] + 11 * image[row][col][2]) / 100;
            image[row][col][0] = gray;
            image[row][col][1] = gray;
            image[row][col][2] = gray;
        }
    }
    printf("Successfully Converted image to Grayscale.\n");
}

int main(){
    int choice;
    char filename[256];

    while(1 == 1){
        printf("   ARRAY-BASED IMAGE PROCESSOR   \n");
        if (width > 0 && height > 0) {
            printf(" [Active Image in Memory: %d x %d pixels]\n", width, height);
        } else {
            printf("   [No Image Loaded in Memory]\n");
        }
        printf("Please slect one of the following options: \n");
        printf("-------------------------------------------------\n");
        printf(" 1. Load Image from PPM (P3) File\n");
        printf(" 2. Crop Image\n");
        printf(" 3. Rotate Image (90 deg Clockwise)\n");
        printf(" 4. Resize Image (Scale Down)\n");
        printf(" 5. Flip Image (Horizontal / Vertical)\n");
        printf(" 6. Convert to Grayscale\n");
        printf(" 7. Invert Colors (Negative)\n");
        printf(" 8. Save Image to PPM (P3) File\n");
        printf(" 0. Exit\n");
        printf("-------------------------------------------------\n");
        printf("Enter your choice: ");

        if(scanf("%d", &choice) != 1){
            while (getchar() != '\n');
            printf("\nPlease enter a valid option.\n");
            continue;
        }

        if(choice == 0){
            printf("\nExiting Image Processor\n");
            break;
        }

        if(choice >= 2 && choice <= 9 && (width == 0 || height == 0)){
            printf("\nPlease load an image (Option 1)\n");
            continue;
        }

        switch(choice){
            case 1:
                printf("Enter input PPM filename (e.g., image.ppm): ");
                scanf("%s", filename);
                load_image(filename);
                break;

            case 2:{
                int start_w, start_h, cw, ch;
                printf("Current dimensions: Width=%d, Height=%d\n", width, height);
                printf("Enter Start column and Start row: ");
                scanf("%d %d", &start_w, &start_h);
                printf("Enter Crop Width and Crop Height: ");
                scanf("%d %d", &cw, &ch);
                crop_image(start_w, start_h, cw, ch);
                break;
            }

            case 3:
                rotate_90_clockwise();
                break;

            case 4:{
                int nw, nh;
                printf("Current dimensions: Width=%d, Height=%d\n", width, height);
                printf("Enter New Width and New Height (Max %d): ", SIDE);
                scanf("%d %d", &nw, &nh);
                resize_image(nw, nh);
                break;
            }

            case 5:{
                int mode;
                printf("Enter 1 for Horizontal Flip, 2 for Vertical Flip: ");
                scanf("%d", &mode);
                if(mode == 1 || mode == 2){ 
                    invert_image(mode);
                }
                else{
                    printf("\nInvalid flip mode.\n");
                }
                break;
            }

            case 6:
                apply_grayscale();
                break;

            case 7:
                invert_colors();
                break;

            case 8:
                printf("Enter output PPM filename (e.g. output.ppm): ");
                scanf("%255s", filename);
                save_image(filename);
                break;

            default:
                printf("\nInvalid choice! Select 0-9.\n");
        }
    }

    return 0;
}