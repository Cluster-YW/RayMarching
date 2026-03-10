#version 430 core
in vec2 vTexCoord; // 0-1范围的全屏UV
out vec4 FragColor;

uniform sampler2D sdf_tex; // SDF纹理（R32F格式）
uniform vec2 resolution;   // 屏幕分辨率
uniform vec2 rayOrigin;    // 光线起点（像素坐标）
uniform vec2 rayDir;       // 光线方向（归一化向量）

// 绘制线段辅助函数
float lineDist(vec2 p, vec2 a, vec2 b) {
  vec2 pa = p - a;
  vec2 ba = b - a;
  float h = clamp(dot(pa, ba) / dot(ba, ba), 0.0, 1.0);
  return length(pa - ba * h);
}

void main() {
  // 当前像素坐标（像素空间，左下角原点）
  vec2 uv = gl_FragCoord.xy;

  // ==========================================
  // 1. 背景SDF可视化（先绘制背景，方便调试）
  // ==========================================
  // 采样SDF：将像素坐标转换为纹理坐标（0-1）
  vec2 texCoord = uv / resolution;

  // 注意：OpenGL纹理坐标原点是左下角，与gl_FragCoord一致，无需翻转
  float sdfValue = texture(sdf_tex, texCoord).r;

  // 可视化SDF：将距离映射到灰度
  // 内部（负值）显示为红色调，外部（正值）显示为灰度
  vec3 bgColor;
  if (abs(sdfValue) < 1.0) {
    bgColor = vec3(1.0, 1.0, 1.0);
  } else if (sdfValue < 0.0) {
    // 内部：红色，越深表示越深
    bgColor =
        vec3(0.5, 0.0, 0.0) + vec3(0.5) * smoothstep(-100.0, 0.0, sdfValue);
  } else {
    // 外部：灰度，越远越亮
    bgColor = vec3(0.5) - vec3(0.5) * (1.0 - exp(-sdfValue / 100.0));
  }

  // ==========================================
  // 2. Ray Marching 算法
  // ==========================================
  vec2 ro = rayOrigin;
  vec2 rd = normalize(rayDir);

  float t = 0.0;
  vec2 p = ro;
  float d = 0.0;

  // 记录步进点用于可视化
  vec2 stepPoints[16];
  int stepCount = 0;
  bool hit = false;

  const int MAX_STEPS = 64;
  const float MAX_DIST = 1000.0;
  const float HIT_THRESHOLD = 0.5; // 精确命中阈值（保持0.5）
  const float UNDERSTEP = 0.95;    // 保守步进系数（关键！）

  // 安全限制：最大步数和最大距离
  for (int i = 0; i < MAX_STEPS; i++) {
    p = ro + rd * t;

    // 边界检查：超出屏幕停止
    if (p.x < 0.0 || p.x > resolution.x || p.y < 0.0 || p.y > resolution.y) {
      break;
    }

    // 采样SDF：注意坐标转换
    vec2 sampleUV = p / resolution;
    d = texture(sdf_tex, sampleUV).r;

    // 记录步进点（最多记录前16步）
    if (stepCount < 16) {
      stepPoints[stepCount] = p;
      stepCount++;
    }

    // 命中检测：距离小于0.5像素（根据需求调整阈值）
    if (abs(d) < HIT_THRESHOLD) {
      hit = true;
      break;
    }

    // 安全步进：注意！如果d为负（在内部），我们不应该继续向前步进
    // 在正确的SDF光线追踪中，我们应该始终朝表面移动
    // 如果我们在内部，需要特殊处理（这里简单处理为停止）
    if (d < 0.0) {
      // 在物体内部，说明上一步迈太大了，或者起点就在内部
      break;
    }

    t += clamp(d * UNDERSTEP, 0.05, 150.0);

    // 防止步进过小导致无限循环（当d接近0时）
    if (d < 0.001)
      break;
  }

  // ==========================================
  // 3. 可视化叠加
  // ==========================================
  vec3 color = bgColor;
  vec3 rayColor = vec3(1.0, 0.2, 0.2); // 红色

  if (!hit) {
    rayColor = vec3(0.2, 0.2, 1.0); // 蓝色
  }

  // 绘制射线轨迹（红色线段）
  float rayLine = lineDist(uv, ro, ro + rd * 1000.0);
  if (rayLine < 1.0) {
    color = rayColor;
  }

  // 绘制步进点（绿色圆点，大小与步长成正比）
  for (int i = 0; i < stepCount; i++) {
    float distToPoint = length(uv - stepPoints[i]);
    // 圆点半径：基础3像素 + 步长的1/10（体现"安全距离"概念）
    float radius = 3.0 + float(i) * 0.5;

    if (distToPoint < radius) {
      // 内部亮绿色，边缘暗绿色
      float intensity = 1.0 - (distToPoint / radius);
      color = mix(color, vec3(0.0, 1.0, 0.0), intensity * 0.9);
    }
  }

  // 绘制命中点（蓝色大圆点）
  if (hit) {
    float distToHit = length(uv - p);
    if (distToHit < 8.0) {
      color = vec3(0.2, 0.4, 1.0); // 蓝色
    }
  }

  // 绘制起点（白色小方块）
  vec2 delta = abs(uv - ro);
  if (delta.x < 4.0 && delta.y < 4.0) {
    color = vec3(1.0);
  }

  FragColor = vec4(color, 1.0);
}