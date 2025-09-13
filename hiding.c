//oop：面向对象
//二：隐藏pthis指针和属性
/**********************
*
*   如果不隐藏pthis指针，
*   yue->print(yue);
*   yue->say(yue);
*   这两句代码来回调用指针，将函数指针封装进类之后反而要比直接调用函数麻烦，显得多次一举，没有起到简化代码的作用
*
**********************/
/**********************
*
*   由于觉得直接用pthis->属性这样的方式将属性直接暴露出来不安全
*   因此使用接口函数将属性隐藏
*
**********************/
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef char string[20];

typedef struct GirlPrivate
{
    int age;
    string name;
}GirlPrivate;

typedef struct Girl Girl;
typedef struct Girl
{
//属性给它彻底隐藏
//放在私密无法访问的地方
//    int age;
//    string name;
    /*我知道你不会听，但是请永远不要使用这个指针*/
    void* inner;

    void (*destroy)();
    void (*print)();
    void (*say)();
    int  (*getAge)();
    void (*setAge)(int age);
    const char* (*getname)();
    void (*setname)(const char* name);
}Girl;

//所有的函数里都不包含pthis，但是函数体中却又要使用pthis
//因此创建一个全局this指针，指向当前操作的对象
Girl* pthis = NULL;

//通过带参宏定义一个pthis跳转的指令，就不用频繁使用丑陋的直接写法
#define G_Cast(object) (pthis = (object)) 

Girl* createGirl();
Girl* createGirlWhthArgs(int age,const string name);
void girl_print();
void girl_say();
void girl_destroy();
int girl_getAge();
void girl_setAge(int age);
const char* girl_getname();
void girl_setname(const char* name);

int main()
{
    Girl* qing = createGirlWhthArgs(25,"晴晴");
    qing->print();
    qing->say();

    Girl* quan = createGirlWhthArgs(18,"泉泉");
    quan->print();
    quan->say();

    qing->print();
    //这里的yue->print()因为在创建quan的时候pthis指向了quan，因此打印出来还是quan
    //因此在使用后续行为时要及时跳转当前指针pthis
    //直接的(pthis = quan/yue) —>print();太过丑陋
    //因此在最前面使用带参宏进行强替
    G_Cast(qing)->setName("我的宝贝");

    G_Cast(qing)->print();
    G_Cast(quan)->print();

    G_Cast(qing)->destroy();
    G_Cast(quan)->destroy();
    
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
    girl->inner = calloc(1,sizeof(GirlPrivate));
    if(!girl->inner)
    {
        return NULL;
    }
    girl->print = girl_print;
    girl->destroy = girl_destroy;
    girl->say = girl_say;

    girl->getAge = girl_getAge;
    girl->setAge = girl_setAge;
    girl->getName = girl_getName;
    girl->setName = girl_setName;

    
//this指针指向本对象
    pthis = girl;
    return girl;
}

Girl* createGirlWhthArgs(int age,const string name)
{
    Girl *girl = createGirl();
    if(!girl)
        return NULL;
    ((GirlPrivate*)(girl -> inner))-> age = age;
    strcpy(((GirlPrivate*)(girl -> inner))->name,name);
    return girl;
}

void girl_print()
{
    GirlPrivate* gp = pthis->inner;
    printf("%d %s\n",gp->age,gp->name);
}

void girl_say()
{
    GirlPrivate* gp = pthis->inner;
    printf("我是%s,嘤嘤嘤~\n",gp->name);
}

void girl_destroy()
{
    free(pthis->inner);
    free(pthis);
    pthis->NULL;
}

int girl_getAge()
{
    GirlPrivate* gp = pthis->inner;
    return gp->age;
};

void girl_setAge(int age)
{
    GirlPrivate* gp = pthis->inner;
    gp->age = age;
};

const char* girl_getname()
{
    GirlPrivate* gp = pthis->inner;
    return gp->name;
};

void girl_setname(const char* name)
{
    GirlPrivate* gp = pthis->inner;
    strcpy(gp->name,name);
};