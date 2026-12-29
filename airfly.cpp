#include<stdio.h> 
#define Hight 30 
#define Lenth 200
#include<Windows.h>
#include <conio.h>
#include<time.h>
typedef struct SqList {
	int x,y;
} Point;
int Speed=50;
int count=0;
int pre_x[50][50];
int pre_y[50][50];
Point q[2500];
int front=0,rear=0;
void Happy() {
	int x, y;
	for (y = 0; y < 50; y++) {
		printf("                                       "); 
		for (x = 0; x < 50; x++) {
			// 边框
			if (y == 0 || y == 49 || x == 0 || x == 49) {
				printf("0");
			}
			// 中心笑脸
			else if ((y == 22 && (x == 23 || x == 27)) ||
			         (y == 26 && x >= 23 && x <= 27)) {
				printf("0");
			} else {
				printf(".");
			}
		}
		printf("\n");
	}
}

void enq(int x ,int y) {

	q[rear++]=(Point) {
		x,y
	};

}//尾插
Point deq() {
	return q[front++];
}//取队头
int isEmpty() {
	return front>=rear;
}
void PrintfPuzzle2(char a[50][50],int speed) {
	for (int i = 0; i <= 49; i++) {
		printf("                                                                          ");
		for (int j = 0; j <= 49; j++) {

			if (a[i][j]=='#') {
				printf("\033[42m \033[0m");
			} else if(a[i][j]=='.') {
				printf("%c",a[i][j]);
			} else {
				printf("\033[41m \033[0m");
			}
		}
		printf("\n");
	}

	Sleep(speed);

}
void PrintfPuzzle(char a[50][50]) {
	for (int i = 0; i <= 49; i++) {
		printf("                                                                          ");
		for (int j = 0; j <= 49; j++) {


			printf("%c", a[i][j]);

		}
		printf("\n");
	}

	//Sleep(10);

}
void DfsMaze(char a[50][50],int x,int y,int Ob) {
	int dirs[4][2] = { { -2,0 },{ 2,0 },{ 0,-2 },{ 0,2} };

	for (int i=0; i < 4; i++) {
		int r = rand() % 4;//保证四个都被随机交换
		int t = dirs[i][0];
		dirs[i][0] = dirs[r][0];
		dirs[r][0] = t;
		t = dirs[i][1];
		dirs[i][1] = dirs[r][1];
		dirs[r][1] = t;
	}//此时方向都被交换过

	for (int d = 0; d < 4; d++) {
		int nx = x + dirs[d][0];
		int ny = y + dirs[d][1];
		//判断是否未出界且为可开辟道路
		if (nx > 0 && nx < 49 && ny >0 && ny < 49 && a[nx][ny] == ' ') {
			a[(x + nx) / 2][(y + ny)/ 2] = '.';
			a[nx][ny] = '.';//同时置空两个格子
			system("cls");
			if(Ob==1){
			PrintfPuzzle(a);	
			}
			
			DfsMaze(a, nx, ny,Ob);
		}
	}

}
void MakePuzzle2(char a[50][50]) {
	for (int i = 0; i <= 49; i++) {
		for (int j = 0; j <= 49; j++) {
			if (i == 0 || j == 0 || j == 49 || i == 49) {
				a[i][j] = '0';
			} else {
				a[i][j] = ' ';
			}
		}
	}
}
void ShuGun(char a[50][50], int Colume) {
	int count = 4;
	int i = 1, j = Colume;
	while (a[i][Colume] != '0') {
		if (count == 4) {
			if (i == count) {
				a[i - count][j] = '0';
			} else {
				a[i - count][j] = '.';
			}
		}
		a[i][j] = '0';
		i++;
		system("cls");
		PrintfPuzzle(a);
	}
	return;
}
void Fang(char a[50][50], int Colume) {
	int count = 2;
	int i =1 , j = Colume;
	while (a[i][Colume] != '0' && a[i][Colume-1] != '0') {
		if (count >= 2) {
			if(i == count) {
				a[i - count][j] = '0';
				a[i - count][j - 1] = '0';
			} else {
				a[i - count][j] = '.';
				a[i - count][j - 1] = '.';
			}



		}
		a[i][j] = '0';
		a[i][j - 1] = '0';
		a[i-1][j -1] = '0';
		a[i - 1][j] = '0';
		i++;
		system("cls");
		PrintfPuzzle(a);
	}


}
void LikeL(char a[50][50], int Colume) {
	int i = 1, j = Colume;
	int count1 =4, count2 = 1;
	while (a[i][Colume] != '0' && a[i][Colume+1] != '0') {
		if (count1 >= 4) {
			if (i == count1) {
				a[i - count1][j] = '0';
			} else {
				a[i - count1][j] = '.';
			}


		}
		if (count2 >= 1) {
			if (i == count2) {
				a[i - count2][j + 1] = '0';
			} else {
				a[i - count2][j + 1] = '.';
			}

		}
		a[i][j] = '0';
		a[i][j + 1] = '0';
		system("cls");
		PrintfPuzzle(a);
		i++;

	}
}
void InitalPuzzle(char a[Hight][Lenth]){
	for(int i=0;i<Hight;i++){
		for(int j=0;j<Lenth;j++){
			if(i==0 || i==(Hight-1)){
				a[i][j]='0';
			}
			else{
				a[i][j]=' ';
			}
		}
	}
}
void ShowPuzzle(char a[Hight][Lenth]){
	for(int i=0;i<Hight;i++){
		printf("                                                       "); 
		for(int j=0;j<Lenth;j++){
			if (a[i][j]=='#') {
				printf("\033[42m \033[0m");		
			}
			else if(a[i][j]=='@'){
				printf("\033[41m \033[0m");

			} 
		else{
			printf("%c",a[i][j]);
		}	
		}	
		printf("\n"); 
	}
	}
void Up(char a[Hight][Lenth],int x,int y){
	a[x][y]=' ';
	int nx=x-1;
	int ny=y+1;
	if(a[nx][ny]=='0'||a[nx][ny]=='#' ){
	printf("                                                                GameOver!!!\n");
	printf("                                                                马上复活！！！\n");
	Sleep(1000);
	return ;	
	}
	else if(a[nx][ny]=='*'){
		count++;
	}
	a[nx][ny]='@';
	if(count==5){
		system("cls"); 
		Happy();
		Sleep(10000);
	}
}	
void Down(char a[Hight][Lenth],int x,int y){
	a[x][y]=' ';
	int nx=x+1;
	int ny=y+1;
	
	if(a[nx][ny]=='0'||a[nx][ny]=='#' ){
	printf("                                                                  GameOver!!!\n");
	printf("                                                                  马上复活！！！");
	Sleep(1000);
	return ;		
	}
	else if(a[nx][ny]=='*'){
		count++;
	}
	a[nx][ny]='@';
	if(count==5){
		system("cls");
		Happy();
		Sleep(10000);
	}

}
void star(int n, int m) {
	int i = 1;
	int flag = 1;
	while (i <= m/2) {
		system("cls");
		//string s(i,'  ');

		printf("                                                            -------------------------------------------------------------------------------");

		printf("\n");

		//暂设3车
		printf("%*s", m - i, "");
		printf("                              |   [\x1b[32m=====\x1b[0m]              [\x1b[31m-----\x1b[0m]              [\x1b[33m=====\x1b[0m]              [\x1b[34m=====\x1b[0m]    |\n");

		printf("%*s", i, "");
		printf("%*s", i, "");
		printf("|    \x1b[32mO\x1b[0m   \x1b[32mO\x1b[0m                \x1b[31mo\x1b[0m   \x1b[31mo\x1b[0m                \x1b[33mO\x1b[0m   \x1b[33mo\x1b[0m                \x1b[34m0\x1b[0m   \x1b[34m0\x1b[0m     |  \n");

		printf("%*s", i, "");
		printf("%*s", i, "");
		printf("|      \x1b[32m3\x1b[0m                    \x1b[31mA\x1b[0m                    \x1b[33mm\x1b[0m                    \x1b[34m3\x1b[0m       |\n");

		printf("%*s", i, "");
		printf("             	    	    |    HELLO!              DontHappy?            TODAY!               LetsGo!   |\n");
		printf("%*s", i, "");
		printf("                              |   \x1b[32m俄罗斯方块\x1b[0m          \x1b[31m ##DFSE#\x1b[0m               \x1b[33m##BFS##\x1b[0m             \x1b[34m##小蓝##\x1b[0m   |\n");





		printf("                                                            -------------------------------------------------------------------------------\n");
		printf("                                                           					    PUZZLE!!!                                                            ");
		if (i == m / 2) {
			Sleep(2000);
		}
		printf("\n");



		Sleep(n);



		i++;
	}
	//back(i,n);
	fflush(stdout);


}
void Times(){
	int count =10;
	while(count >=0){
		Sleep(10);
		count--;
	}
}
void clearKeyboardBuffer(void){
    // 只要缓冲区里还有按键，就读取并丢弃
    while (_kbhit())
    {
        _getch();
    }
}
void MakeMountain(char a[Hight][Lenth]){

	for(int i=1;i<Hight-1;i++){
			int c=rand()%Lenth+1;
			int d=rand()%Lenth+1;
			int b=rand()%Lenth+1;
			int e=rand()%Lenth+1;
			a[i][c]='#';
			a[i][b]='#';
			a[i][d]='#';
			if(a[i][e+1]!='#'){
				a[i][e]='*';	
			}		
	} 
} 
void ShowPanel(){
		printf("                                            ++++++++++++++++++++\n");
		printf("                                            |    计分板*%d      |\n",count);
		printf("                                            |    按1进入设置   |\n");
		printf("                                            ++++++++++++++++++++\n");
		printf("\n");
    	printf("\n");
} 
void MakePuzzleT(char a[50][50]) {
	for (int i = 0; i <= 49; i++) {
		for (int j = 0; j <= 49; j++) {
			if (i == 0 || j == 0 || j == 49 || i == 49) {
				a[i][j] = '0';
			} else {
				a[i][j] = '.';
			}
		}
	}


}
void ZanTing(){
	int n;
	system("cls");
	printf("                                          ******************************\n");
	printf("                                          |  1,请输入1调节速度         |\n");
	printf("                                          | 2,请输入2,夸一下作者 O.o ! |\n");
	printf("                                          ++++++++++++++++++++++++++++++\n"); 
	scanf("%d",&n);
	if (n==1){
		printf("请输入速度越小越快,建议为250左右");
		scanf("%d",&Speed);
	}
	int e;
	printf("输入任意退出");
	scanf("%d",&e); 
} 
void WalkPuzzle(char a[50][50],int x,int y,int speed) {
	//走迷宫可以一步一步算
	int dirs[4][2] = { { -1,0 },{ 1,0 },{ 0,-1 },{ 0,1 } };
	for (int i = 0; i < 4; i++) {
		int r = rand() % 4;//保证四个都被随机交换
		int t = dirs[i][0];
		dirs[i][0] = dirs[r][0];
		dirs[r][0] = t;
		t = dirs[i][1];
		dirs[i][1] = dirs[r][1];
		dirs[r][1] = t;
	}//此时方向都被交换过
	for (int d = 0; d < 4; d++) {
		int nx = x + dirs[d][0];
		int ny = y + dirs[d][1];
		//判断是否未出界且为可开辟道路
		if (nx > 0 && nx < 49 && ny >0 && ny < 49 && a[nx][ny] == '.') {

			a[nx][ny] = '#';
			system("cls");
			//Sleep();
			PrintfPuzzle2(a,speed);


			WalkPuzzle(a, nx, ny,speed);
			a[nx][ny] = '.';
			system("cls");
			PrintfPuzzle2(a,speed);
			if (nx == 47 && ny == 47) {
				printf("迷宫生成完成,输入任意结束");
				int S;
				scanf("%d",&S);
				return;
			}
		}
	}
}
void BFSWalk(char a[50][50],int x,int y,int t) {
	front = 0;
	rear = 0;
	int dirs[4][2]= {{0,1},{0,-1},{1,0},{-1,0}};

	// 前驱先全部置 -1，表示无来源
	for(int i = 0; i < 50; i++) {
		for(int j = 0; j < 50; j++) {
			pre_x[i][j] = -1;
			pre_y[i][j] = -1;
		}
	}

	enq(x,y);
	a[x][y]='#';
	pre_x[x][y] = -1;
	pre_y[x][y] = -1;

	while(!isEmpty()) {
		Point cur = deq();
		int nx = cur.x;
		int ny = cur.y;

		if(nx == 47 && ny == 47) {
			// 先把所有 # 恢复成 .
			for(int i = 0; i < 50; i++) {
				for(int j = 0; j < 50; j++) {
					if(a[i][j] == '#') a[i][j] = '.';
				}
			}
			// 回溯最短路径
			int tx = nx, ty = ny;
			while(tx != -1 && ty != -1) {
				a[tx][ty] = '#';
				int lastx = pre_x[tx][ty];
				int lasty = pre_y[tx][ty];
				tx = lastx;
				ty = lasty;
			}
			system("cls");
			PrintfPuzzle2(a,t);
			printf("BFS 到达终点！最短路径已标出，任意键继续\n");
			int s;
			scanf("%d",&s);
			return;
		}

		for(int k=0; k<4; k++) {
			int cx = nx + dirs[k][0];
			int cy = ny + dirs[k][1];
			if(cx>0 && cx<49 && cy>0 && cy<49 && a[cx][cy]=='.') {
				a[cx][cy]='#';
				pre_x[cx][cy] = nx;
				pre_y[cx][cy] = ny;
				enq(cx,cy);
				system("cls");
				PrintfPuzzle2(a,t);
				Sleep(t);
			}
		}
	}
}
void SystemTools(){
	//system("ipconfig");
	system("cls");
	printf("！系统工具！\n");
	printf("++++++++++++++++++++++++++++++++++++++\n");
	printf("1,查看网络配置          6,注册表编辑器\n");
	printf("2,查看进程              7,用户列表\n");
	printf("3,查看端口              8,本地AI\n");
	printf("4.查看用户              9,打开控制面板\n");
	printf("5.系统信息              10,关机\n");
	printf("++++++++++++++++++++++++++++++++++++++\n"); 
	printf("请输入编号\n");
	int a;
	scanf("%d",&a);
	switch(a){
		case 1: system("ipconfig /all");break;
		case 2: system("tasklist");break;
		case 3: system("netstat -ano");break;
		case 4: system("netuser");break;
		case 5: system("systeminfo");break;
		case 6: system("regedit");break;
		case 7: system("net' 'user");break;
		case 8: system("cls");break;
		case 9: system("control");break;
		case 10:system("shutdown");break;
		default:printf("NO");
	} 
}
void InitInterface(){
	printf("       小游戏！  （开始前请把终端全屏）  输入任意键回车继续\n");
	int Began;
	scanf("%d",&Began);
	star(40,60);
	printf("---------------------------------\n");
	printf("1. 俄罗斯方块（不能玩只能看，非常不建议！！）\n2，迷宫模拟深度优先 \n3，迷宫模拟广度优先 \n4，宇宙超级无敌好玩的飞机模拟，评委2026年度游戏（非常建议，唯一一个能玩的）\n5, 系统工具\n");
	printf("请输入游戏编号\n"); 
	printf("+++++++++++++++++++++++++++++++++\n");
} 
int main(){
	while(1){
	srand((unsigned)time(NULL));
	InitInterface();
	int ChooseGame;
	scanf("%d",&ChooseGame);
	if(ChooseGame==1){
		printf("Welcome To ELS CURVE ");
				char a[50][50];
				MakePuzzleT(a);
				int t = 1;
				int Choose1, Choose2, Choose3;
				while (t == 1) {
					Choose1 = rand() % 47 + 2;
					Choose2 = rand() % 47 + 2;
					Choose3 = rand() % 47 + 2;
					ShuGun(a, Choose1);
					Fang(a, Choose2);
					LikeL(a, Choose3);
				}
	}
	else if(ChooseGame==2){
	
			printf("Welcome To DFS \n");
			printf("1，显示迷宫生成过程   2，不显示过程");
			int Ob=0;
			scanf("%d",&Ob);
			
				
				char a[50][50];
				MakePuzzle2(a);
				a[1][1] = ' ';
				DfsMaze(a,1,1,Ob);
				a[47][47] = '.';
				
				printf("成功生成，输入speed开始走迷宫 ( 0.0 )! \n");
				int t;
				scanf("%d",&t);

				WalkPuzzle(a,1,1,t);
		
	}
	else if(ChooseGame==3){
		printf("Welcome To Bfs\n");
		printf("1，显示迷宫生成过程   2，不显示过程");
				
				char a[50][50];
				MakePuzzle2(a);
				a[1][1] = ' ';
				int Obs;
				scanf("%d",&Obs);

				DfsMaze(a,1,1,Obs);
				a[47][47] = '.';
				printf("成功生成，输入speed开始走迷宫 ( 0.0 )! \n");
				int t;
				scanf("%d",&t);
				BFSWalk(a,1,1,t);
				
		
	}
	else if(ChooseGame==4){
		char a[Hight][Lenth]; 
	InitalPuzzle(a);
	MakeMountain(a);
	printf("倒计时结束开始游戏，吃到所有的*即为胜利,您也可以设置游戏速度,中途按1可以暂停哦 0.0\n");
	
	Sleep(5000);
	system("cls");
	printf("3");
	Sleep(1000);
	system("cls"); 
	printf("2");
	Sleep(1000);
	system("cls"); 
	printf("1");
	system("cls");
	Sleep(1000); 
	int x=10,y=1;
    while(1){
   	if(_kbhit()){
       	char ch=_getch();
		if(ch=='1'){
			ZanTing(); 
			//游戏暂停 
		clearKeyboardBuffer();
		}
		else{
		Up(a,x,y);
   		x=x-1;
   		y=y+1;
   		clearKeyboardBuffer();
   		Sleep(Speed);
   		system("cls"); 
   		ShowPanel();
   		ShowPuzzle(a);
		  	}	
   		}
		else{
		Sleep(Speed);	
		Down(a,x,y);
   		system("cls");
		ShowPanel();
   		ShowPuzzle(a); 
   		x=x+1;
   		y=y+1;	
		}
	}
		}
	else{
		int ST=1;
		while(ST){
			SystemTools();
			
			printf("输入1重新选择,0退出程序");
			scanf("%d",&ST);
			if(ST==0){
				system("cls");
			} 
				
		}
	
		
		
	}
		}
}
