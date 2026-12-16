//1=>true
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <vector>
#include <string>
using namespace std;

class essential{
public:
    int hight=(7+2);
    int length=(7+2);
    int mines_num=3;
    int wnum=0;
    int lnum=0;
    vector<vector<char>> board = vector<vector<char>>(hight, vector<char>(length));
    vector<vector<char>> flag = vector<vector<char>>(hight, vector<char>(length));
    vector<vector<bool>> visible = vector<vector<bool>>(hight, vector<bool>(length));
    bool dead=false;
    bool safe=false;
    bool again=false;
};

class input{
public:
    int vertical;
    int horizontal;
    int action;
};

class colors{
public:
    int red = 31;
    int green = 32;
    int yellow = 33;
    int blue = 34;
    int purple = 35;
    int grey = 90;
    int turquoise = 96;
    int light_green = 92;
    int light_red = 91;
    int light_yellow = 93;

};

void set_board(int& x, int& y){
    cout << "Size of the board(x):";
    cin >> x;
    cout << "Size of the board(y):";
    cin >> y;
    x+=2;
    y+=2;
}

void set_color(int color){
    cout << "\033[" << color << "m";
}
void reset_color(){
    cout << "\033[0m";
}

void look(char chr){
    colors c;
    switch(chr){
        case '1' :
            set_color(c.blue);
            break;
        case '2' :
            set_color(c.green);
            break;
        case '3' :
            set_color(c.light_red);
            break;
        case '4' :
            set_color(c.light_yellow);
            break;
        case '5' :
            set_color(c.purple);
            break;
        case '6' :
            set_color(c.turquoise);
            break;
        case '7' :
            set_color(c.yellow);
            break;
        case '8' :
            set_color(c.grey);
            break;
        case 'X' :
            set_color(c.red);
            break;
    }

}

void initializatiion(vector<vector<char>>& brd, vector<vector<char>>& flg, vector<vector<bool>>& vis, int le, int hi){
    brd.assign(hi, vector<char>(le));
    flg.assign(hi, vector<char>(le));
    vis.assign(hi, vector<bool>(le));
    for(int i=0;i<hi;i++){
        for(int j=0;j<le;j++){
            brd[i][j]='0';
            flg[i][j]='0';
            vis[i][j]=false;

        }
    }
}

void out(vector<vector<char>>& brd, int le, int hi){
    char chr=64;
    int whole=0;
    int rest=0;
    for(int i=0;i<(hi-1);i++){
        for(int j=0;j<(le-1);j++){
            if(i==0 && j==0){
                cout << "  ";
                for(int n=1;n<to_string(hi).length();n++){
                    cout << " ";
                }
                if((le-2)>26){
                    whole=((le-2)/26);
                    rest=((le-2)%26);
                    for(int n=0;n<26;n++){
                        cout << "  ";
                    }
                    for(int k=1;k<whole;k++){
                        for(int l=0;l<26;l++){
                            chr+=k;
                            cout << chr << " ";
                            chr-=k;
                        }
                    }
                    for(int m=0;m<rest;m++){
                        chr+=whole;
                        cout << chr<< " ";
                        chr-=whole;
                    }
                    cout << "\n";
                    if((hi-2)>9){
                        cout << "  ";
                        for(int n=1;n<to_string(hi).length();n++){
                            cout << " ";
                        }
                    }
                    else{
                        cout << "  ";
                    }
                }
            }
            else if(i==0){
                chr+=(j%26);
                if(j%26==0){
                    chr=90;
                }
                cout << chr << " ";
                chr-=(j%26);
                if(j%26==0){
                    chr=64;
                }
            }
            else if( j==0){
                for(int k=0;k<to_string(hi).length()-to_string(i).length();k++){
                    cout << " ";
                }
                cout << i << " ";
            }
            else{
                look(brd[i][j]);
                cout << brd[i][j] << " ";
                reset_color();
            }
        }
        cout << "\n";
    }
}

void vout(vector<vector<char>>& brd,vector<vector<char>>& flg, vector<vector<bool>>& vis, int le, int hi){
    colors c;
    char chr=64;
    int whole=0;
    int rest=0;
    for(int i=0;i<(hi-1);i++){
        for(int j=0;j<(le-1);j++){
            if(i==0 && j==0){
                cout << "  ";
                for(int n=1;n<to_string(hi).length();n++){
                    cout << " ";
                }
                if((le-2)>26){
                    whole=((le-2)/26);
                    rest=((le-2)%26);
                    for(int n=0;n<26;n++){
                        cout << "  ";
                    }
                    for(int k=1;k<whole;k++){
                        for(int l=0;l<26;l++){
                            chr+=k;
                            cout << chr << " ";
                            chr-=k;
                        }
                    }
                    for(int m=0;m<rest;m++){
                        chr+=whole;
                        cout << chr<< " ";
                        chr-=whole;
                    }
                    cout << "\n";
                    if((hi-2)>9){
                        cout << "  ";
                        for(int n=1;n<to_string(hi).length();n++){
                            cout << " ";
                        }
                    }
                    else{
                        cout << "  ";
                    }
                }
            }
            else if(i==0){
                chr+=(j%26);
                if(j%26==0){
                    chr=90;
                }
                cout << chr << " ";
                chr-=(j%26);
                if(j%26==0){
                    chr=64;
                }
            }
            else if( j==0){
                for(int k=0;k<to_string(hi).length()-to_string(i).length();k++){
                    cout << " ";
                }
                cout << i << " ";
            }
            else{
                if(vis[i][j]==true){
                    if(flg[i][j]=='0'){
                        look(brd[i][j]);
                        cout << brd[i][j] << " ";
                        reset_color();
                    }
                    else if(flg[i][j]!='0'){
                        set_color(c.red);
                        cout << 'P' << " ";
                        reset_color();
                    }
                }
                else if(flg[i][j]!='0'){
                    set_color(c.red);
                    cout << 'P' << " ";
                    reset_color();
                }
                else{
                    cout << "- ";
                }
            }
        }
        cout << endl;
    }
}

void lazy(bool frst){
    if(frst==false){
        cout << "Something went wrong....\nTry again.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }

}

void num_mines(int& num, int le, int hi){
    bool first=true;
    do{
        lazy(first);
        cout << "Number of mines: ";
        first=false;
        cin >> num;
    }while(num<1 || num>((le-2)*(hi-2)));
}

void placeing_the_mines(vector<vector<char>>& brd, int number, int le, int hi){
    srand(time(0));

    int x, y, a=0;

    do{
        y=rand()%(le-2)+1;
        x=rand()%(hi-2)+1;
        if(brd[x][y]=='X'){
        }
        else if(brd[x][y]=='0'){
            brd[x][y]='X';
            a++;
        }
    }while(a<number);

}

void counting_the_mines(vector<vector<char>>& brd, int le, int hi){
    int a=48;
    for(int i=1;i<(hi-1);i++){
        for(int j=1;j<(le-1);j++){
            if(brd[i][j]!='X'){
                for(int y=(i-1);y<=(i+1);y++){
                    for(int x=(j-1);x<=(j+1);x++){
                        if(brd[y][x]=='X'){
                            a++;
                        }
                    }
                }
                brd[i][j]=a;
                a=48;
            }
        }
    }
}

void vertical(int& ver, int le){
    int whole=0;
    int rest=0;
    whole=((le-2)/26);
    rest=((le-2)%26);
    bool re=false;
    bool fir=true, frst=true;
    string str;
    char out=64+(le-2), first='A', second='A';
    if(out>26){

    }
    do{
        re=false;
        lazy(fir);
        if(frst==false){
            if((le-2)>26){
                out=whole+64;
                cout << "  " << out << "\n";
                out=64+rest;
            }
            cout << "A-" << out << ": ";
            fir=false;
        }
        frst=false;
        getline(cin,str);
        if(str.length()>=2){
            first=str[0];
            second=str[1];
        }
        if(str.length()==1){
            first=str[0];
        }

        if(str.length()>2 || str.length()<1){
            // cout << "nulla";
            re=true;
        }
        else if(str.length()==1 && (first>(64+le-2) || (first<65))){
            // cout << "egy";
            re=true;
        }
        else if(str.length()==2){
            if(!(first>64 && first<=(64+whole))){
                // cout << "ketto";
                re=true;
            }
            else if(first==(64+whole) && (second<65 || second>(64+rest))){
                // cout << "harom";
                re=true;
            }
            else{
                re=false;
            }
        }
    }while(re);

    if(str.length()==1){
        ver=first-64;
    }
    else{
        ver=((first-64)*26)+(second-64);
    }
}

void horizontal(int& hor, int hi){
    essential e;
    bool first=true;
    do{
        lazy(first);
        cout << "1-" << (hi-2) << ": ";
        first=false;
        cin >> hor;
    }while(hor<1 || hor>(hi-2));
}

void action(int& act){
    bool first=true;
    do{
        lazy(first);
        cout <<"1-> mine, 2-> flag, 3-> de-flag: ";
        first=false;
        cin >> act;
    }while(act<1 || act>3);
}

void getting_input(int& vert, int& hori, int& acti, int le, int hi){
    vertical(vert, le);
    horizontal(hori, hi);
    action(acti);
}

void uncover0(int vert, int hori, vector<vector<char>>& brd, vector<vector<bool>>& vis, int le, int hi){
    int previous, changed;

    vis[vert][hori]=true;
    do{
        previous=changed;
        changed=0;
        for(int i=1;i<(hi-1);i++){
            for(int j=1;j<(le-1);j++){
                if(vis[i][j]==true && brd[i][j]=='0'){
                    for(int y=(i-1);y<=(i+1);y++){
                        for(int x=(j-1);x<=(j+1);x++){
                            vis[y][x]=true;
                            changed++;
                        }
                    }
                }
            }
        }
    }while(changed!=previous);
}

void execute_input(int vert, int hori, int acti, vector<vector<char>>& brd, vector<vector<char>>& flg, vector<vector<bool>>& vis, bool& bl, int le, int hi){
    if(acti==1/*mine*/){
        int changed, previous=0;
        if(brd[vert][hori]=='X'){
            bl=true;
        }
        else if(brd[vert][hori]!='X' && brd[vert][hori]!='0' && vis[vert][hori]==false){
            vis[vert][hori]=true;
        }
        else if(brd[vert][hori]!='X' && brd[vert][hori]!='0' && vis[vert][hori]==true){
            int around, flagged=0;
            around=(brd[vert][hori]-48);

            for(int k=(vert-1);k<=(vert+1);k++){
                for(int l=(hori-1);l<=(hori+1);l++){
                    if(flg[k][l]=='P'){
                        flagged++;
                    }
                }
            }

            if(flagged==around){
                for(int m=(vert-1);m<=(vert+1);m++){
                    for(int n=(hori-1);n<=(hori+1);n++){
                        vis[m][n]=true;
                        if(brd[m][n]=='0'){
                            uncover0(vert,hori, brd, vis, le, hi);
                        }
                        if(brd[m][n]=='X' && flg[m][n]!='P'){
                            bl=true;
                        }
                    }
                }
            }
        }
        else{
            uncover0(vert,hori, brd, vis, le, hi);
        }
    }
    else if(acti==2/*flag*/){
        flg[vert][hori]='P';
    }
    else if(acti==3/*de-flag*/){
        flg[vert][hori]='0';
    }
}

void lose(vector<vector<char>>& brd, int le, int hi){
    cout << "You have lost!\n";
    out(brd, le, hi);
}

void win(vector<vector<char>>& brd, int le, int hi){
    cout << "You have won!\n";
    out(brd, le, hi);
}

void safe(vector<vector<char>>& brd, vector<vector<char>>& flg, int number, bool& sf, int le, int hi){
    essential e;
    int found=0, wrong=0;
    for(int i=1;i<(hi-1);i++){
        for(int j=1;j<(le-1);j++){
            if(brd[i][j]=='X' && flg[i][j]=='P'){
                found++;
            }
            else if(brd[i][j]!='X' && flg[i][j]=='P'){
                wrong++;
            }
            else if(brd[i][j]=='X' && flg[i][j]!='P'){
                wrong++;
            }
        }
    }
    if(wrong==0 && found==number){
        sf=true;
    }
}

void v_only(vector<vector<bool>>& vis, int le, int hi){
    essential e;
    cout << endl;
    for(int i=0;i<hi;i++){
        for(int j=0;j<le;j++){
            cout << vis[i][j];
        }
        cout << endl;
    }
}

void retry(bool& ret, bool& sf, bool& bl){
    char chr;
    bool first=true;;
    cout << "Do you vant to play it again?[Y/N]";
    sf=false;
    bl=false;

    do{
        lazy(first);
        cin >> chr;
        first=false;
    }while(chr!='Y' && chr!='N');

    if(chr=='Y'){
        ret=true;
    }
    else if(chr=='N'){
        cout << "Thank you for playing my game.\n";
        ret=false;
    }
}

int main(){
    essential e;
    input i;

    set_board(e.length, e.hight);
    do{
        initializatiion(e.board, e.flag, e.visible, e.length, e.hight);
        num_mines(e.mines_num, e.length, e.hight);
        placeing_the_mines(e.board, e.mines_num, e.length, e.hight);
        counting_the_mines(e.board, e.length, e.hight);
        while(true){
            vout(e.board, e.flag, e.visible, e.length, e.hight);
            getting_input(i.horizontal, i.vertical, i.action, e.length, e.hight);
            execute_input(i.vertical, i.horizontal, i.action, e.board, e.flag, e.visible, e.dead, e.length, e.hight);
            safe(e.board, e.flag, e.mines_num, e.safe, e.length, e.hight);

            if(e.dead==true){
                lose(e.board, e.length, e.hight);
                retry(e.again, e.safe, e.dead);
                e.lnum++;
                break;
            }
            else if(e.safe==true){
                win(e.board, e.length, e.hight);
                retry(e.again, e.safe, e.dead);
                e.wnum++;
                break;
            }
        }
        cout << "Won: " << e.wnum << "\nLost: " << e.lnum << "\n";
    }while(e.again);
    return 0;
}
