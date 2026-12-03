#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;

static const int hight=(7+2);
static const int length=(7+2);

class essential{
    public:
        int mines_num=3;
        char board[hight][length];
        char flag[hight][length];
        bool visible[hight][length];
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

void initializatiion(char brd[hight][length], char flg[hight][length], bool vis[hight][length]){
    for(int i=0;i<hight;i++){
        for(int j=0;j<length;j++){
            brd[i][j]='0';
            flg[i][j]='0';
            vis[i][j]=false;

        }
    }
}

void out(char brd[hight][length]){
    char chr=64;
    for(int i=0;i<(hight-1);i++){
        for(int j=0;j<(length-1);j++){
            if(i==0 && j==0){
                cout << "  ";
            }
            else if(i==0){
                chr+=j;
                cout << chr << " ";
                chr-=j;
            }
            else if( j==0){
                cout << i << " ";
            }
            else{
                look(brd[i][j]);
                cout << brd[i][j] << " ";
                reset_color();
            }
        }
        cout << endl;
    }
}

void vout(char brd[hight][length],char flg[hight][length], bool vis[hight][length]){
    colors c;

    char chr=64;
    for(int i=0;i<(hight-1);i++){
        for(int j=0;j<(length-1);j++){
            if(i==0 && j==0){
                cout << "  ";
            }
            else if(i==0){
                chr+=j;
                cout << chr << " ";
                chr-=j;
            }
            else if( j==0){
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

void num_mines(int& num){
    bool first=true;
    do{
        lazy(first);
        cout << "Number of mines: ";
        first=false;
        cin >> num;
    }while(num<1 || num>((hight-2)*(length-2)));
}

void placeing_the_mines(char brd[hight][length], int number){
    srand(time(0));

    int x, y, a=0;

    do{
        y=rand()%(length-2)+1;
        x=rand()%(hight-2)+1;
        if(brd[x][y]=='X'){
        }
        else if(brd[x][y]=='0'){
            brd[x][y]='X';
            a++;
        }
    }while(a<number);

}

void counting_the_mines(char brd[hight][length]){
    int a=48;
    for(int i=1;i<(hight-1);i++){
        for(int j=1;j<(length-1);j++){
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

void vertical(int& ver){
    bool first=true;
    char chr, out=64+(length-2);
    do{
        lazy(first);
        cout << "A-" << out << ": ";
        first=false;
        cin >> chr;
    }while(chr<65 || chr>out);

    ver=chr-64;
}

void horizontal(int& hor){
    bool first=true;
    do{
        lazy(first);
        cout << "1-" << (hight-2) << ": ";
        first=false;
        cin >> hor;
    }while(hor<1 || hor>(hight-2));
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

void getting_input(int& vert, int& hori, int& acti){
    vertical(vert);
    horizontal(hori);
    action(acti);
}

void uncover0(int vert, int hori, char brd[hight][length], bool vis[hight][length]){
    int previous, changed;

    vis[vert][hori]=true;
    do{
        previous=changed;
        changed=0;
        for(int i=1;i<(hight-1);i++){
            for(int j=1;j<(length-1);j++){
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

void execute_input(int vert, int hori, int acti, char brd[hight][length], char flg[hight][length], bool vis[hight][length], bool& bl){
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
                             uncover0(vert,hori, brd, vis);
                        }
                        if(brd[m][n]=='X' && flg[m][n]!='P'){
                            bl=true;
                        }
                    }
                }
            }
        }
        else{
            uncover0(vert,hori, brd, vis);
        }
    }
    else if(acti==2/*flag*/){
        flg[vert][hori]='P';
    }
    else if(acti==3/*de-flag*/){
        flg[vert][hori]='0';
    }
}

void lose(char brd[hight][length]){
    cout << "You have lost!\n";
    out(brd);
}

void win(char brd[hight][length]){
    cout << "You have won!\n";
    out(brd);
}

void safe(char brd[hight][length], char flg[hight][length], int number, bool& sf){
    int found=0, wrong=0;
    for(int i=1;i<(hight-1);i++){
        for(int j=1;j<(length-1);j++){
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

void v_only(bool vis[hight][length]){
    cout << endl;
    for(int i=0;i<hight;i++){
        for(int j=0;j<length;j++){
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

    do{
        initializatiion(e.board, e.flag, e.visible);
        num_mines(e.mines_num);
        placeing_the_mines(e.board, e.mines_num);
        counting_the_mines(e.board);
        while(true){
            vout(e.board, e.flag, e.visible);
            getting_input(i.horizontal, i.vertical, i.action);
            execute_input(i.vertical, i.horizontal, i.action, e.board, e.flag, e.visible, e.dead);
            safe(e.board, e.flag, e.mines_num, e.safe);

            if(e.dead==true){
                lose(e.board);
                retry(e.again, e.safe, e.dead);
                break;
            }
            else if(e.safe==true){
                win(e.board);
                retry(e.again, e.safe, e.dead);
                break;
            }
        }
    }while(e.again);
return 0;
}

