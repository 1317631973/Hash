#include<stdio.h>
#include<iostream>
#include<stdlib.h>
#include<string.h>
#include<conio.h>
#define MAXSIZE 10 //通讯录记录数量
#define HASHSIZE 20 //定义表长
using namespace std;

int NUM_NOW = 0;	//记录当前表长
typedef struct	//每一条记录的信息；
{
    char Number[30];		//号码
    char Name[20];			//姓名
    char Address[50];		//地址
    int len = 0;
}Records;

typedef struct Hash
{ //哈希表
    Records *record; 		//数据元素存储基址
    int records_num; 			//当前数据元素个数
    int max_size; 			//最大容量
}*HashTable, HashElem;


//哈希函数，将电话号码每一位求和
int GetHashKey(char ar[])
{
    int len = strlen(ar);
    int key = 0;
    for (int i = 0; i < len; i++){
        key += ar[i] - '0';		//取每个字符对应ASCII码减去‘0’对应ASCII码
    }							//得到每个数字整数值
    return key % HASHSIZE;		//取模，否则下标越界
}

//二次探测再散列法处理冲突
int HandleCollision(HashTable table, int key)
{
    int i = 1; //从2,3,4,5,.......
    while (1)
    {
        i++; 	//从2,3,4,5,.......
        if (i % 2 == 0) {	//key=key+(i/2)*(i/2)
            if (table->record[(key + (i / 2)*(i / 2)) % MAXSIZE].Name[0] == 0) {	//若当前位置未被占用
                return (key + (i / 2)*(i / 2)) % MAXSIZE;
            }
            else if (i % 2 != 0) {	//key=key-(i/2)*(i/2)
                if ((key - (i / 2)*(i / 2)) < 0)
                    continue;		//由于是减法，要注意负数不能取模
            }
            if (table->record[(key - (i / 2)*(i / 2)) % MAXSIZE].Name[0] == 0) {	//若当前位置未被占用
                return (key - (i / 2)*(i / 2)) % MAXSIZE;
            }
        }
    }
    return -1;
}
//创建哈希表
void CreateHashTable(HashTable &table, Records *record, int n)
{
    int key;
    for (int i = 0; i < n; i++)
    {
        key = GetHashKey(record[i].Number);
        if (table->record[key].Name[0] != 0) {	//当前位置被占用，即发生冲突
            key = HandleCollision(table, key);	//调用二次探测再散列法解决冲突
        }
        strcpy_s(table->record[key].Number, record[i].Number);
        strcpy_s(table->record[key].Name, record[i].Name);	//输入当前位置信息
        strcpy_s(table->record[key].Address, record[i].Address);
    }
    table->records_num += n;
    cout << endl << "成功建立哈希表!" << endl;
    cout << "散列表容量为" << HASHSIZE << ", 当前占用容量为" << table->records_num << endl;
}
//键盘输入联系人的记录
void InputRecord(Records *a, HashTable &H)
{
    cout << endl;
    cout << "请输入联系人数量：";
    cin >> NUM_NOW;
    int i;
    cout << "请依次输入联系人的姓名、电话号码、地址，用Tab键隔开" << endl;
    cout << "●\t姓名\t电话号码\t地址" << endl;
    for (i = 0; i < NUM_NOW; i++)
    {
        cout << i + 1 << "\t";
        cin >> a[i].Name >> a[i].Number >> a[i].Address;
    }
    CreateHashTable(H, a, NUM_NOW); //建立散列表存储
    cout << endl;
}

// 显示联系人
void DisplayContacts(HashTable table) {
    cout << endl;
    cout << "通讯录中的联系人：" << endl;
    for (int i = 0; i < MAXSIZE; i++) {
        if (table->record[i].Name[0] != 0) {
            cout << "姓名：" << table->record[i].Name << endl;
            cout << "电话号码：" << table->record[i].Number << endl;
            cout << "地址：" << table->record[i].Address << endl;
            cout << endl;
        }
    }
}

// 删除联系人
void DeleteContact(HashTable &table) {
    cout << endl;
    fflush(stdin);
    char tel[11];
    int p, i;
    cout << "输入要删除联系人的电话号码: ";
    cin >> tel;
    int key = GetHashKey(tel);
    if (strcmp(table->record[key].Number, tel)) {
        key = HandleCollision(table, key);
    }
    if (strcmp(tel, table->record[key].Number) == 0) {
        strcpy_s(table->record[key].Number, "");
        strcpy_s(table->record[key].Name, "");
        strcpy_s(table->record[key].Address, "");
        cout << endl << "删除成功" << endl;
    } else {
        cout << endl << "查无此人！" << endl;
    }
    cout << endl;
}

//按照电话号码寻找
void Search(HashTable table)
{
    cout << endl;
    fflush(stdin);
    char tel[11];
    int p, i;
    cout << "输入联系人号码: ";
    cin >> tel;
    int key = GetHashKey(tel);
    if (strcmp(table->record[key].Number, tel))	//若当前位置对应号码与要查找号码不一致
        //则说明发生过冲突
        key = HandleCollision(table, key); 		//调用函数找到对应位置
    if (strcmp(tel, table->record[key].Number) == 0)
    {
        cout << endl << "查找成功" << endl;
        cout << " 姓名:" << table->record[key].Name << endl;
        cout << " 电话:" << table->record[key].Number << endl;
        cout << " 地址:" << table->record[key].Address << endl;
    }
    else {
        cout << endl << "查无此人！" << endl;
    }
    cout << endl;
}

// 清空联系人
void ClearContacts(HashTable &table) {
    memset(table->record, 0, sizeof(Records) * MAXSIZE);
    table->records_num = 0;
    cout << "通讯录已清空" << endl;
}

//保存至文件
void SaveToFile(Records *a, char file[])
{
    char ch;
    FILE *fp;
    int i;
    cout << endl;
    cout << "为通讯录创建一个文件，请输入文件名：" << endl;
    cin >> file;
    if ((fp=fopen(file, "w")) == NULL)
    {
        cout << "保存失败！" << endl;
        exit(0);
    }
    ch = getchar();
    for (i = 0; i < NUM_NOW; i++)
    {
        // 每行保存一个联系人信息
        fputs(a[i].Name, fp);
        fputc('\t', fp);
        fputs(a[i].Number, fp);
        fputc('\t', fp);
        fputs(a[i].Address, fp);
        fputc('\n', fp);
    }
    fclose(fp);
    cout << "保存成功!" << endl;
    cout << endl;
}

//显示菜单
void Menu()
{
    cout << "1，创建联系人" << endl;
    cout << "2，显示联系人" << endl;
    cout << "3，删除联系人" << endl;
    cout << "4，查找联系人" << endl;
    cout << "5，清空联系人" << endl;
    cout << "6，退出通讯录" << endl;
}

//主函数
int main()
{
    Records record[MAXSIZE];
    HashElem table;
    HashTable numbertable;
    numbertable = &table;
    numbertable->record = (Records*)malloc(sizeof(record[0])*HASHSIZE);
    memset(numbertable->record, 0, sizeof(record[0])*HASHSIZE);
    numbertable->max_size = HASHSIZE;
    numbertable->records_num = 0;
    FILE *fp;
    char filename[10];
    int choice = 0;
    while (choice != 4) {
        Menu();
        cout << ">>";
        cin >> choice;
        switch (choice)
        {
            case 1:
                InputRecord(record, numbertable);
                break; //创建新的通讯录。
            case 2:
                DisplayContacts(numbertable);//显示联系人
                break;
            case 3:
                DeleteContact(numbertable);//删除联系人
                break;
            case 4:
                Search(numbertable);
                break; 	//查询某联系人的信息
            case 5:
                ClearContacts(numbertable);//清空联系人
                break;
            case 6:
                return 0;//退出通讯录。
            default:
                break;
        }
        system("pause");
        system("cls");
    }
    SaveToFile(record, filename);
    return 0;
}

