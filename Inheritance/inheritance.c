#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <stdint.h>
#include <malloc.h>

typedef double real;
#define SUPER(object) (&object->super)
/*@抽象一个形状类，抽象基类*/
typedef struct Shape
{
    double (*getArea)();  //获取面积 
    void (*print)();    //打印形状信息
} Shape;

double shape_getArea(Shape* pthis)
{
    assert(!"can't call base class virtual function");
    return 0;
}

void shape_print(Shape* pthis)
{
    assert(!"can't call base class virtual function shape_print");
}

/*@子类：正方形*/
typedef struct Rect
{
    real length;    //长
    real width;     //宽
    double (*getArea)();
    void   (*print)();
}Rect;

Rect* createRect();
Rect* createRectWithArgs(real len,real w);
double rect_getArea(Rect* pthis);
void  rect_print(Rect* pthis);

/*@子类：立方体*/
typedef struct Cube
{
    Rect super;     //继承自矩形类（父类必须作为第一个成员）
    real height;    //高

}

Cube* createCube();
Cube* createCubeWithArgs(real len,real w,real height);
double Cube_getArea(Rect* pthis);
void  Cube_print(Rect* pthis);

int main()
{
    Rect *rect = createRectWithArgs(5,6);
    //printf("%.2lf\n",rect_getArea(rect));     直接调用子类
    Cube* cube = createCubeWithArgs(5,6,7);
    printf("%.2lf\n",cube_getArea(cueb));
    
    return 0;
}

Rect* createRect()
{
    Rect* rect = calloc(1,sizeof(Rect));
    if(!rect)
    {
        return NULL;
    }
    return rect;
};

Rect* createRectWithArgs(real len,real w)
{
    Recr* rect = createRect();
    if(!rect)
    {
        return NULL;
    }
    rect -> length = len;
    rect -> width = w;
    return rect;
};

double rect_getArea(Rect* pthis)
{
    return pthis->length * pthis->width;
};

void  rect_print(Rect* pthis)
{
    printf("Rect(%.2lf,%.2lf)\n",pthis->length,pthis->width);
};

Cube* createCube()
{
    Cube* cube = calloc(1,sizeof(Cube));
    if(!cube)
    {
        return NULL;
    }
    return cube;
};

Cube* createCubeWithArgs(real len,real w,real height)
{
    Cube* cube = createCube();
    if(!cube)
    {
        return NULL;
    }

    SUPER(cube)->length = len;
    SUPER(cube)->width = w;
    cube->height = h;
    return cube;
};

double Cube_getArea(Rect* pthis)
{
    return SUPER(pthis) -> length * SUPER(pthis)->width*pthis->height;
};

void  Cube_print(Rect* pthis)
{
    printf("Cube(%.2lf,%.2lf,%.2lf)\n",SUPER(pthis)->length,SUPER(pthis)->width,SUPER(pthis)->height);
};