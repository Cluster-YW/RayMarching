#version 430 core

layout(local_size_x = 16, local_size_y = 16) in;
layout(rgba8, binding = 0) uniform image2D img_output;

// 形状类型定义
const int SHAPE_CIRCLE = 0;
const int SHAPE_BOX = 1; // 轴对齐矩形
const int SHAPE_LINE = 2; // 线段

struct Shape {
    vec4 data;
    // (x,y,type,radius)
    vec4 size;
    // (width/2, height/2, /, /)
};

uniform Shape shapes[8]; // 最多支持8个形状
uniform int shapeCount; // 形状数量
uniform int opMode; 
// 0 = union, 1 = intersect, 2 = subtract
// 0 = 并集, 1 = 交集, 2 = 差集

// 圆形SDF
float circleSDF(vec2 p, vec2 c, float r) {
    return length(p - c) - r;
}

// 矩形SDF
// c为中心, b为半宽高
float boxSDF(vec2 p, vec2 c, vec2 b) {
    vec2 d = abs(p - c) - b; // 轴向距离
    return length(max(d, 0.0)) + 
        min(max(d.x, d.y), 0.0);
}

// 线段SDF
// a, b为端点
float lineSDF(vec2 p, vec2 a, vec2 b) {
    vec2 pa = p - a;
    vec2 ba = b - a;

    float baDot = dot(ba, ba);
    if (baDot < 0.0001) return length(pa); // 线段长度为0，退化成点

    float h = clamp(dot(pa, ba) / dot(ba, ba), 0.0, 1.0);
    // 获得投影点
    return length(pa - ba * h); // 到投影点距离
}

// 形状选择器
float mapShape(vec2 p, Shape s) {
    int type = int(s.data.z);
    if (type == SHAPE_CIRCLE) {
        return circleSDF(p, s.data.xy, s.data.w);
    } else if (type == SHAPE_BOX) {
        return boxSDF(p, s.data.xy, s.size.xy);
    } else if (type == SHAPE_LINE) {
        // 线段用data.xy和size.xy作为两个端点
        return lineSDF(p, s.data.xy, s.size.xy);
    }
    return 99999.0;
}

// 布尔运算
float opUnion(float d1, float d2) { return min(d1, d2); }
float opIntersect(float d1, float d2) { return max(d1, d2); }
float opSubtract(float d1, float d2) { return max(d1, -d2); }

void main() {
    ivec2 coord = ivec2(gl_GlobalInvocationID.xy);
    ivec2 img_size = imageSize(img_output);
    if (coord.x >= img_size.x || coord.y >= img_size.y) return;
    
    vec2 uv = vec2(coord);

    float d = 99999.0;
    
    if(shapeCount == 0){
        imageStore(img_output, coord, vec4(0.0));  // 黑色空场景
        return;
    }

    for (int i = 0; i < shapeCount; i++) {
        float di = mapShape(uv, shapes[i]);
        
        if (i == 0) {
            d = di;
        } else {
            if (opMode == 0) d = opUnion(d, di);
            else if (opMode == 1) d = opIntersect(d, di);
            else if (opMode == 2) d = opSubtract(d, di);
        }
    }
    
    vec4 color;
    
    // d : (-inf,inf) -> (-1,1)
    float normDist = d / 100.0;
    normDist = clamp(normDist, -1.0, 1.0);

    if (abs(d) < 2.0){
        color = vec4(1.0, 1.0, 1.0, 1.0); 
        // 边界线：白色 
    } else if (d<0.0){
        float intensity = clamp(-normDist, 0.0, 1.0);
        color = vec4(0.0, 0.2, 0.5+intensity*0.5, 1.0);
        // 内部：蓝色，深浅变化
    } else{
        float band = fract(d/20.0);

        if (band < 0.1) {
            color = vec4(0.3, 0.3, 0.3, 1.0);
        }
        else{
            color = vec4(vec3(0.5+0.5*normDist),1.0);
        }
    }

    imageStore(img_output, coord, color);
}