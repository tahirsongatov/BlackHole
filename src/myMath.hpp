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

vec2 ScalarAdd(const vec2 &a,const float num);
vec4 ScalarAdd(const vec4 &a,const float num);
vec4 ScalarMinus(const float num, const vec4 &a);
vec2 ScalarMinus(const float num,const vec2 &a);
vec4 VecExp(const vec4 &a);
vec2 VecMinus(const vec2 &a,const vec2 &b);
vec4 VecAdd(const vec4 &a, const vec4 &b);
vec2 VecAdd(const vec2 &a, const vec2 &b);
vec2 ScalarDivide(const vec2 &a,const float num);
vec2 ScalarProd(const vec2 &a,const float num);
vec4 ScalarProd(const vec4 &a,const float num);
vec4 VecSin(const vec4 &a);
vec2 VecCos(const vec2 &a);
vec4 VecTanh(const vec4 &a);
vec4 VecDivide(const vec4 &a,const vec4 &b);
float dot(const vec2 &a,const vec2 &b);
vec2 VecProd(const vec2 &a,const vec2 &b);