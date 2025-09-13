//oop：面向对象
//一：封装思想
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
/*
面向对象的四大特征：
1、抽象：对事物进行抽象，抽象属性，抽象行为
    1.1属性：一类事物的共同特征，人类：年龄 姓名 编号  性别
    1.2行为：一类事物的共同行为，人类：吃饭 睡觉 脚（走路，跑步，跳）说话...
2、封装
    把抽象出来的属性和行为，组合起来，封装成为一个类（结构体）
3、继承
    人类->男人、女人
    基类（父类）
    派生类（子类）
    子类继承自父类，子类就拥有了父类的所有属性和行为
4、多态
    在父子对象之间，可以发生多态行为
    当有父类指针指向子类对象的时候，调用父类的行为，会调用子类的行为
    对同一消息，能作出不同的反应
*/

//定义一个girl类 属性：年龄 姓名 行为：说话 其他：输出自己的信息

typedef char string[20];

/***********
 * 
 * 
 * 重要知识点：结构体内部虽然不可以定义函数，但是可以定义函数指针
 * 面向对象的思想依次将行为函数封装进类中
 * 
 * 
 * ************/

//类中的函数指针进行了自引用，需要进行一个结构体的前向声明
typedef struct Girl Girl;
typedef struct Girl
{
    //属性（变量）：
    int age;
    string name;
    //行为（函数）：
    //这里的函数指针在刚定义完时是野指针！后续使用的时候需要提前进行初始化
    void (*destroy)(Girl* pthis);
    void (*print)(Girl* pthis);
    void (*say)(Girl* pthis);
}Girl;

Girl* createGirl();
Girl* createGirlWhthArgs(int age,const string name);
void girl_print(Girl* pthis);
void girl_say(Girl* pthis);
void girl_destroy(Girl* pthis);

int main()
{
    Girl* yue = createGirlWhthArgs(25,"月月");
    girl_print(yue);
    girl_say(yue);

    yue->print(yue);
    yue->say(yue);
    girl_destroy(yue);
    return 0;
}

Girl* createGirl()
{
    Girl *girl = calloc(1,sizeof(Girl));
    //assert(girl != NULL);
    if(!girl)
    {
        return NULL;
    }
    //函数的名称就是函数地址！类中定义的函数指针可以直接指向函数名称
    girl->print = girl_print;
    girl->destroy = girl_destroy;
    girl->say = girl_say;
    return girl;
}

Girl* createGirlWhthArgs(int age,const string name)
{
    Girl *girl = createGirl();
    if(!girl)
        return NULL;
    girl -> age = age;
    strcpy(girl->name,name);
    return girl;
}

void girl_print(Girl* pthis)
{
    printf("%d %s\n",pthis->age,pthis->name);
}

void girl_say(Girl* pthis)
{
    printf("我是%s,嘤嘤嘤~\n",pthis->name);
}

void girl_destroy(Girl* pthis)
{
    free(pthis);
}