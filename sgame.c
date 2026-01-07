#include<stdio.h>
#include<stdlib.h>
#include<conio.h>
#include<windows.h>  // For Sleep()

int length=30,breadth=30,x,y,fruitx,fruity,flag,gamend,score;
int tailx[100],taily[100];
int body=0;

// Wrapper to emulate Turbo C's delay()
void delay(int milliseconds){
    Sleep(milliseconds); // Sleep() takes milliseconds
}

void makelogic(){
    int i;
    int prevx,prevy,prev2x,prev2y;
    prevx=tailx[0];
    prevy=taily[0];
    tailx[0]=x;
    taily[0]=y;

    for(i=1;i<body;i++){   // FIXED INDEXING
        prev2x=tailx[i];
        prev2y=taily[i];
        tailx[i]=prevx;
        taily[i]=prevy;
        prevx=prev2x;
        prevy=prev2y;
    }

  switch(flag){
    case 1:
      {x--;
      break;}
    case 2:
      {x++;
       break;}
    case 3:
      {y--;
      break;}
    case 4:
      {y++;
      break;}
  }

  if(x==0 || x==length || y==0 || y==breadth)
  {
    gamend=1;
  }

  for(i=0;i<body;i++){   // self collision
      if(x==tailx[i] && y==taily[i])
          gamend=1;
  }

  if(x==fruitx && y==fruity){
    label3:
  fruitx=rand()%(length-2)+2;//remainder comes under 20,so fruits be inside box
  if(fruitx==0)
    goto label3;//if fruit comes on border
    
  label4:
  fruity=rand()%(breadth-2)+2;//remainder comes under 20,so fruits be inside box
  if(fruity==0)
    goto label4;
    score+=10;
    body++;

  }  
} //control snake

void input(){
  if(kbhit()){
    switch(getch()){
      case 'w':
        {flag=1;
        break;}
      case 's':
        {flag=2;
        break;}
      case 'a':
        {flag=3;
        break;}
      case 'd':
        {flag=4;
        break;}
    }
  }
}

void setup(){
  x=length/2;
  y=breadth/2;//snake be in centre position
  
  label1:
  fruitx=rand()%(length-2)+2;//remainder comes under 20,so fruits be inside box
  if(fruitx==0)
    goto label1;//if fruit comes on border
    
  label2:
  fruity=rand()%(breadth-2)+2;//remainder comes under 20,so fruits be inside box
  if(fruity==0)
    goto label2;
    gamend=0;
    score=0;
    body=0;
}

void draw(){
  system("cls"); //alternate of clrscr()ssdddfe
  int i,j,k,l;
  for(i=1;i<=length;i++){
    for(j=1;j<=breadth;j++){
      if(i==1 || i==length || j==1 || j==breadth){
        printf("* ");
      }
      else {
        if(i==x && j==y){ //so the game work in the box
          printf("s "); //snakehead position
        }
        else if(i==fruitx && j==fruity){
          printf("@ "); //fruit position
        } 
        else{
            l=0;
            for(k=0;k<body;k++){
                if(i==tailx[k] && j==taily[k]){
                    printf("o ");
                    l=1;
                    break;
                }
            }
            if(l==0)
          printf("  ");
        }
      }
    }
    printf("\n");
  }
  printf("point is\n %d",score);
}

int main(){
  setup();
  while (gamend!=1){
    input();
    draw();
    makelogic();
    delay(160);  // Delay 100 milliseconds, adjust for speed
  }
   
  system("cls");
  printf("GAME OVER\n");
  printf("Final Score: %d\n",score);
  return 0;
}

// #include<stdio.h>
// #include<stdlib.h>
// #include<conio.h>
// //#include<windows.h>
// int length=30,breadth=30,x,y,fruitx,fruity,flag,gamend,score;
// int tailx[100],taily[100];
// int body=0;

// void makelogic(){
//     int i;
//     int prevx,prevy,prev2x,prev2y;
//     prevx=tailx[0];
//     prevy=taily[0];
//     tailx[0]=x;
//     taily[0]=y;

//     for(i=1;i<body;i++){   // FIXED INDEXING
//         prev2x=tailx[i];
//         prev2y=taily[i];
//         tailx[i]=prevx;
//         taily[i]=prevy;
//         prevx=prev2x;
//         prevy=prev2y;
//     }

//   switch(flag){
//     case 1:
//       {x--;
//       break;}
//     case 2:
//       {x++;
//        break;}
//     case 3:
//       {y--;
//       break;}
//     case 4:
//       {y++;
//       break;}
//   }

//   if(x==0 || x==length || y==0 || y==breadth)
//   {
//     gamend=1;
//   }

//   for(i=0;i<body;i++){   // self collision
//       if(x==tailx[i] && y==taily[i])
//           gamend=1;
//   }

//   if(x==fruitx && y==fruity){
//     label3:
//   fruitx=rand()%(length-2)+2;//remainder comes under 20,so fruits be inside box
//   if(fruitx==0)
//     goto label3;//if fruit comes on border
    
//   label4:
//   fruity=rand()%(breadth-2)+2;//remainder comes under 20,so fruits be inside box
//   if(fruity==0)
//     goto label4;
//     score+=10;
//     body++;

//   }  
// } //control snake

// void input(){
//   if(kbhit()){
//     switch(getch()){
//       case 'w':
//         {flag=1;
//         break;}
//       case 's':
//         {flag=2;
//         break;}
//       case 'a':
//         {flag=3;
//         break;}
//       case 'd':
//         {flag=4;
//         break;}
//     }
//   }
// }

// void setup(){
//   x=length/2;
//   y=breadth/2;//snake be in centre position
  
//   label1:
//   fruitx=rand()%(length-2)+2;//remainder comes under 20,so fruits be inside box
//   if(fruitx==0)
//     goto label1;//if fruit comes on border
    
//   label2:
//   fruity=rand()%(breadth-2)+2;//remainder comes under 20,so fruits be inside box
//   if(fruity==0)
//     goto label2;
//     gamend=0;
//     score=0;
//     body=0;
// }

// void draw(){
//   system("cls"); //alternate of clrscr()ssdddfe
//   int i,j,k,l;
//   for(i=1;i<=length;i++){
//     for(j=1;j<=breadth;j++){
//       if(i==1 || i==length || j==1 || j==breadth){
//         printf("* ");
//       }
//       else {
//         if(i==x && j==y){ //so the game work in the box
//           printf("s "); //snakehead position
//         }
//         else if(i==fruitx && j==fruity){
//           printf("@ "); //fruit position
//         } 
//         else{
//             l=0;
//             for(k=0;k<body;k++){
//                 if(i==tailx[k] && j==taily[k]){
//                     printf("o ");
//                     l=1;
//                     break;
//                 }
//             }
//             if(l==0)
//           printf("  ");
//         }
//       }
//     }
//     printf("\n");
//   }
//   printf("point is\n %d",score);
// }

// int main(){
//   setup();
//   while (gamend!=1){
//     input();
//     draw();
//     makelogic();
//   }
   
//   return 0;
// }
