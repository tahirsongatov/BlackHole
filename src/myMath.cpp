#include<cmath>

struct vec4{
    float x,y,z,w;
    vec4(float x, float y,float z,float w): x(x),y(y),z(z),w(w){}
};

struct vec2 {
    float x, y;
    vec2(float x, float y): x(x),y(y){}
    vec2 yx() {
        return vec2(y,x);
    }
    vec4 xyyx() {
        return vec4(x,y,y,x);
    }
};

vec2 ScalarAdd(const vec2 &a,const float num){
    return vec2(a.x+num,a.y+num);
}
vec4 ScalarAdd(const vec4 &a,const float num){
    return vec4(a.x+num,a.y+num,a.z+num,a.w+num);
}
vec4 ScalarMinus(const float num, const vec4 &a){
    return vec4(num-a.x,num-a.y,num-a.z,num-a.w);
}
vec2 ScalarMinus(const float num,const vec2 &a){
    return vec2(num-a.x,num-a.y);
}
vec4 VecExp(const vec4 &a) {
    return vec4(expf(a.x),expf(a.y),expf(a.z),expf(a.w));
}
vec2 VecMinus(const vec2 &a,const vec2 &b) {
    return vec2(a.x - b.x,a.y-b.y);
}
vec4 VecAdd(const vec4 &a, const vec4 &b){
    return vec4(a.x+b.x,a.y+b.y,a.z+b.z,a.w+b.w);
}
vec2 VecAdd(const vec2 &a, const vec2 &b){
    return vec2(a.x+b.x,a.y+b.y);
}
vec2 ScalarDivide(const vec2 &a,const float num) {
    return vec2(a.x/num,a.y/num);
}
vec2 ScalarProd(const vec2 &a,const float num){
    return vec2(a.x*num,a.y*num);
}
vec4 ScalarProd(const vec4 &a,const float num){
    return vec4(a.x*num,a.y*num,a.z*num,a.w*num);
}
vec4 VecSin(const vec4 &a){
    return vec4(sinf(a.x),sinf(a.y),sinf(a.z),sinf(a.w));
}
vec2 VecCos(const vec2 &a){
    return vec2(cosf(a.x),cosf(a.y));
}
vec4 VecTanh(const vec4 &a){
    return vec4(tanhf(a.x),tanhf(a.y),tanhf(a.z),tanhf(a.w));
}
vec4 VecDivide(const vec4 &a,const vec4 &b){
    return vec4(a.x/b.x,a.y/b.y,a.z/b.z,a.w/b.w);
}
float dot(const vec2 &a,const vec2 &b){
    return a.x*b.x + b.y*a.y;
}
vec2 VecProd(const vec2 &a,const vec2 &b){
    return vec2(a.x*b.x,a.y*b.y);
}