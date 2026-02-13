#include<iostream>
#include<string>
#include<fstream>


std::string arr[1000];

int d_table[10][10] = {
    {0,1,2,3,4,5,6,7,8,9},
    {1,2,3,4,0,6,7,8,9,5},
    {2,3,4,0,1,7,8,9,5,6},
    {3,4,0,1,2,8,9,5,6,7},
    {4,0,1,2,3,9,5,6,7,8},
    {5,9,8,7,6,0,4,3,2,1},
    {6,5,9,8,7,1,0,4,3,2},
    {7,6,5,9,8,2,1,0,4,3},
    {8,7,6,5,9,3,2,1,0,4},
    {9,8,7,6,5,4,3,2,1,0}
};

int p_table[8][10] = {
    {0,1,2,3,4,5,6,7,8,9},
    {1,5,7,6,2,8,3,0,9,4},
    {5,8,0,3,7,9,6,1,4,2},
    {8,9,1,6,0,4,3,5,2,7},
    {9,4,5,3,1,2,6,8,7,0},
    {4,2,8,6,5,7,3,9,0,1},
    {2,7,9,3,8,0,6,4,1,5},
    {7,0,4,6,9,1,3,2,5,8}
};


bool adhaarvalid(std::string s){
    int n=s.length();
    if(n!=12){
        return false;
    }
    for(char c:s){
      if(!std::isdigit(static_cast<unsigned char>(c)))
        return false;  
    }
    
    int checksum=0;
    int pos=0;
    for(int i=n-1; i>=0; i--){
        int digit = s[i]-'0';
        int permuted = p_table[pos % 8][digit];
         checksum = d_table[checksum][permuted];
        ++pos;
    }
    return (checksum==0);

}

int k=0;

void store(std::string *adhaar){
        
        arr[k]=*adhaar;
        k++;
    
}

void drop(){
    for(int i=0; i<1000; i++){
        arr[i]='0';
    }
}



void file(int *BJP,int *INC,int *AAP,int *CPI,std::string *max){
    if(*BJP>*INC && *BJP>*AAP && *BJP>*CPI){
            *max="BJP (Bhartiya janta party)";
        }
        else if (*AAP>*INC && *BJP<*AAP && *AAP>*CPI){
            *max="AAP (aam admi party)";
        }
        else if(*CPI>*INC && *CPI>*AAP && *BJP<*CPI){
            *max="CPI (comunist party of india)";
        }
        else if(*CPI<*INC && *INC>*AAP && *INC>*BJP) {
            *max="INC (Indian national congress party)";
        }
        else{
            std::cout<<"NO ONE HAS VOTED YET"<<"\n";
        }

    std::ofstream file;
    file.open("results.txt");

    if(!file){
        std::cout<<"ERROR OCCURED WHILE SAVING FILE";
    }
    file<<"VOOTING BOOTH (12.5)"<<"\n";
    file<<"VOTING RESULTS "<<"\n";
    file<<"BJP: "<<(*BJP)<<"\n";
    file<<"INC: "<<(*INC)<<"\n";
    file<<"AAP: "<<(*AAP)<<"\n";
    file<<"CPI: "<<(*CPI)<<"\n";
    file<<"WINNER = "<<*max<<"\n";

}

void votecount(int no,int *BJP,int *INC,int *AAP,int *CPI,std::string adhaar){
    std::string max;
    std::string password ="RKO619aa";
    switch (no)
    {
    case 1:
        (*BJP)++;
        break;
    case 2:
        (*INC)++;
        break;
    case 3:
        (*AAP)++;
        break; 
    case 4:
        (*CPI)++;
        break;
    case 5:
        if(adhaar=="200033801506"){
            int i=3;
           while(i>=1){
           std::string pass;
           std::cout<<"ENTER THE PASSWORD TO ACESS THE RESULT "<<i<<" (TRIES LEFTED) : "<<"\n";
           std::cin>>pass;
           if(pass==password){
              file(BJP,INC,AAP,CPI,&max);
              std::cout<<"RESULTS file has been SAVED  \n";
              std::cout<<"VOOTING BOOTH HAS BEEN CLOSED \n";
              break;
           }
           else{
             std::cout<<"WRONG PASSWORD\n";
             std::cout<<"RETRY\n";
             i--;
           }
        
         }
         if(i<1){
            std::cout<<"YOU CANT ACESS THE RESULTS  \n";
            std::cout<<"VOOTING BOOTH HAS BEEN CLOSED \n";
            std::cout<<"DATA ERASED \n";
        }
        }
        break;
    default:
        std::cout<<"invalid no\n";
        break;
    }
}

bool check(std::string adhaar){
    
    for(int i=0; i<1000; i++){
        if(arr[i]==adhaar){
            return true;
        }
    }
    return false;
}
void vote(int *no,int *BJP,int *INC,int *AAP,int *CPI,std::string *adhaar){

    if(adhaarvalid(*adhaar)){


        std::cout<<"VALID ADHAAR NUMBER \n";
        if(check(*adhaar)==0 || *adhaar=="200033801506"){
        store(adhaar);
        std::cout<<"NOW YOU CAN VOTE \n";
        std::cout<<"Select your party : \n";
        std::cout<<" 1) BJP :\n";
        std::cout<<" 2) INC:\n";
        std::cout<<" 3) AAP :\n";
        std::cout<<" 4) CPI :\n";
        if(*adhaar=="200033801506"){
            std::cout<<" 5) RESULT & SAVE FILE : \n";
        }

        std::cout<<"ENTER THE SERIAL NO WHOM YOU LIKE TO VOTE :\n";
        std::cin>>*no;

        votecount(*no,BJP,INC,AAP,CPI,*adhaar);

        if(*no<5){
        std::cout<<"Your vote have been submmited \n";
        std::cout<<"THX FOR VOTING \n";}
        }
        else{
            std::cout<<"YOU CAN'T VOTE TWICE\n";
            std::cout<<"YOU HAD VOTED BEFORE\n";
        }
    }
    else{
        std::cout<<"UNVALID ADHAAR NUMBER \n";
    }

    
}



int main(){
    int BJP=0,INC=0,AAP=0,CPI=0;
    int no;
    bool restart=1;
    while(restart==1){
        int BJP=0,INC=0,AAP=0,CPI=0;
        int no;
    do{
      std::string adhaar;
      std::cout<<"ENTER YOUR 12-digit ADHAAR NUMBER: ";
      std::cin>>adhaar;
      vote(&no,&BJP,&INC,&AAP,&CPI,&adhaar);
    }while(no!=5);

      char res;
      std::cout<<"WANT TO RETART ? (Y/N) : ";
      std::cin>>res;
      if(res=='Y'||res=='y'){
         restart=1;
         drop();
       }
       else if(res=='N'||res=='n'){
        restart=0;
        drop();
       }
       else{
        std::cout<<"Invalid Input\n";
        restart=0;
       }
     }
}
 