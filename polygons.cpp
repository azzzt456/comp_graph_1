// polygons.cpp
// Task 2:  руг, эллипс, многослойный квадрат и треугольник (OpenGL + GLFW + GLAD)

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <cmath>

// константа числа ѕи (чтобы не ругалс€ MSVC)
const float PI = 3.14159265358979323846f;

const char* vertexShaderSource = R"(
#version 330 core
layout(location = 0) in vec2 vPosition;
layout(location = 1) in vec3 vColor;
out vec3 fColor;
void main() {
    gl_Position = vec4(vPosition, 0.0, 1.0);
    fColor = vColor;
}
)";

const char* fragmentShaderSource = R"(
#version 330 core
in vec3 fColor;
out vec4 FragColor;
void main() {
    FragColor = vec4(fColor, 1.0);
}
)";

void checkCompileErrors(GLuint shader, const char* type) {
    GLint success;
    GLchar infoLog[1024];
    if (std::string(type) != "PROGRAM") {
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(shader, 1024, NULL, infoLog);
            std::cerr << "ERROR (" << type << "): " << infoLog << "\n";
        }
    }
    else {
        glGetProgramiv(shader, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(shader, 1024, NULL, infoLog);
            std::cerr << "ERROR (PROGRAM): " << infoLog << "\n";
        }
    }
}

// ============== √≈Ќ≈–ј÷»я ‘»√”– ==============

std::vector<float> makeCircle(float cx, float cy, float r, int segments) {
    std::vector<float> data;
    data.push_back(cx); data.push_back(cy);  // центр
    data.push_back(1.0f); data.push_back(1.0f); data.push_back(1.0f); // белый центр

    for (int i = 0; i <= segments; i++) {
        float angle = (2 * PI * i) / segments;
        float x = cx + cosf(angle) * r;
        float y = cy + sinf(angle) * r;
        float red = fabs(cosf(angle)); // цвет зависит от угла
        data.push_back(x); data.push_back(y);
        data.push_back(red); data.push_back(0.2f); data.push_back(0.3f);
    }
    return data;
}

std::vector<float> makeEllipse(float cx, float cy, float r, int segments, float yScale) {
    std::vector<float> data;
    data.push_back(cx); data.push_back(cy);
    data.push_back(1.0f); data.push_back(1.0f); data.push_back(1.0f);

    for (int i = 0; i <= segments; i++) {
        float angle = (2 * PI * i) / segments;
        float x = cx + cosf(angle) * r;
        float y = cy + sinf(angle) * r * yScale;
        float green = fabs(sinf(angle));
        data.push_back(x); data.push_back(y);
        data.push_back(0.2f); data.push_back(green); data.push_back(0.4f);
    }
    return data;
}

std::vector<float> makeSquare(float cx, float cy, float halfSize, float gray) {
    std::vector<float> data = {
        cx - halfSize, cy + halfSize, gray,gray,gray,
        cx - halfSize, cy - halfSize, gray,gray,gray,
        cx + halfSize, cy - halfSize, gray,gray,gray,

        cx + halfSize, cy - halfSize, gray,gray,gray,
        cx + halfSize, cy + halfSize, gray,gray,gray,
        cx - halfSize, cy + halfSize, gray,gray,gray,
    };
    return data;
}

std::vector<float> makeTriangle(float cx, float cy, float r) {
    std::vector<float> data;
    for (int i = 0; i < 3; i++) {
        float angle = i * (2 * PI / 3);
        float x = cx + cosf(angle) * r;
        float y = cy + sinf(angle) * r;
        float rC = (i == 0) ? 1.0f : 0.2f;
        float gC = (i == 1) ? 1.0f : 0.2f;
        float bC = (i == 2) ? 1.0f : 0.2f;
        data.push_back(x); data.push_back(y);
        data.push_back(rC); data.push_back(gC); data.push_back(bC);
    }
    return data;
}

// ============== ’≈Ћѕ≈– ƒЋя VAO ==============

GLuint makeVAO(const std::vector<float>& verts) {
    GLuint VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(float), verts.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    return VAO;
}

// ============== MAIN ==============

int main() {
    if (!glfwInit()) { std::cerr << "GLFW init failed\n"; return -1; }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(500, 500, "Polygons", NULL, NULL);
    if (!window) { std::cerr << "Window failed\n"; glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to init GLAD\n"; return -1;
    }

    // компил€ци€ шейдеров
    GLuint vs = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vs, 1, &vertexShaderSource, NULL);
    glCompileShader(vs); checkCompileErrors(vs, "VERTEX");
    GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fs, 1, &fragmentShaderSource, NULL);
    glCompileShader(fs); checkCompileErrors(fs, "FRAGMENT");
    GLuint prog = glCreateProgram();
    glAttachShader(prog, vs); glAttachShader(prog, fs);
    glLinkProgram(prog); checkCompileErrors(prog, "PROGRAM");
    glDeleteShader(vs); glDeleteShader(fs);

    // создаЄм фигуры
    auto circle = makeCircle(-0.6f, 0.4f, 0.2f, 64);
    auto ellipse = makeEllipse(0.6f, 0.4f, 0.2f, 64, 0.6f);
    auto triangle = makeTriangle(0.6f, -0.4f, 0.25f);

    // многослойные квадраты
    std::vector<std::vector<float>> squares;
    for (int i = 0; i < 8; i++) {
        float gray = 1.0f - (float)i / 7.0f;
        float half = 0.35f * gray;
        squares.push_back(makeSquare(0.0f, -0.1f, half, gray));
    }

    // VAOs
    GLuint vaoCircle = makeVAO(circle);
    GLuint vaoEllipse = makeVAO(ellipse);
    GLuint vaoTriangle = makeVAO(triangle);

    std::vector<GLuint> vaoSquares;
    for (auto& sq : squares) vaoSquares.push_back(makeVAO(sq));

    // sizes
    GLsizei countCircle = circle.size() / 5;
    GLsizei countEllipse = ellipse.size() / 5;
    GLsizei countTriangle = triangle.size() / 5;
    GLsizei countSquare = squares[0].size() / 5; // у квадрата всегда 6 вершин

    // главный цикл
    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.15f, 0.17f, 0.2f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(prog);

        glBindVertexArray(vaoCircle);
        glDrawArrays(GL_TRIANGLE_FAN, 0, countCircle);

        glBindVertexArray(vaoEllipse);
        glDrawArrays(GL_TRIANGLE_FAN, 0, countEllipse);

        for (auto vao : vaoSquares) {
            glBindVertexArray(vao);
            glDrawArrays(GL_TRIANGLES, 0, countSquare);
        }

        glBindVertexArray(vaoTriangle);
        glDrawArrays(GL_TRIANGLES, 0, countTriangle);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
