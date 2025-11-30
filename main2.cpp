#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iostream>

struct Particle {
    glm::vec3 Position;
    glm::vec3 Velocity;
    glm::vec4 Color;
    float Life;
};

struct Ground {
    glm::vec3 Position;
    glm::vec3 Scale;
};

struct ChristmasTree {
    glm::vec3 Position;
    float Height;
    float Radius;
};

struct WoodenHouse {
    glm::vec3 Position;
    glm::vec3 Scale;
};

// شیدرها
const char* vertexShaderSource = R"(
#version 330 core
layout(location=0) in vec3 aPos;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
void main(){
    gl_Position = projection * view * model * vec4(aPos,1.0);
}
)";

const char* fragmentShaderSource = R"(
#version 330 core
out vec4 FragColor;
uniform vec4 objectColor;
void main(){
    FragColor = objectColor;
}
)";

GLuint CompileShader(GLenum type, const char* source){
    GLuint shader = glCreateShader(type);
    glShaderSource(shader,1,&source,nullptr);
    glCompileShader(shader);
    int success;
    glGetShaderiv(shader,GL_COMPILE_STATUS,&success);
    if(!success){
        char infoLog[512];
        glGetShaderInfoLog(shader,512,nullptr,infoLog);
        std::cout << "Shader compilation error:\n" << infoLog << std::endl;
    }
    return shader;
}

GLuint CreateShaderProgram(){
    GLuint vertex = CompileShader(GL_VERTEX_SHADER,vertexShaderSource);
    GLuint fragment = CompileShader(GL_FRAGMENT_SHADER,fragmentShaderSource);
    GLuint program = glCreateProgram();
    glAttachShader(program,vertex);
    glAttachShader(program,fragment);
    glLinkProgram(program);
    int success;
    glGetProgramiv(program,GL_LINK_STATUS,&success);
    if(!success){
        char infoLog[512];
        glGetProgramInfoLog(program,512,nullptr,infoLog);
        std::cout << "Shader linking error:\n" << infoLog << std::endl;
    }
    glDeleteShader(vertex);
    glDeleteShader(fragment);
    return program;
}

glm::vec4 lerpColor(const glm::vec4& start, const glm::vec4& end, float t){
    return start*(1.0f-t) + end*t;
}

int main(){
    srand((unsigned int)time(0));
    if(!glfwInit()){
        std::cout << "Failed to initialize GLFW\n";
        return -1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1920,1080,"Chernobyl Slow Motion Explosion",NULL,NULL);
    if(!window){
        std::cout << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
        std::cout << "Failed to initialize GLAD\n";
        return -1;
    }

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_DEPTH_TEST);

    GLuint shaderProgram = CreateShaderProgram();

    // Quad برای ذره و اشیاء ساده
    float quadVertices[] = {
        -0.15f,-0.15f,0.0f,
         0.15f,-0.15f,0.0f,
         0.15f, 0.15f,0.0f,
        -0.15f, 0.15f,0.0f
    };
    GLuint quadIndices[] = {0,1,2, 2,3,0};
    GLuint VAO,VBO,EBO;
    glGenVertexArrays(1,&VAO);
    glGenBuffers(1,&VBO);
    glGenBuffers(1,&EBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER,VBO);
    glBufferData(GL_ARRAY_BUFFER,sizeof(quadVertices),quadVertices,GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof(quadIndices),quadIndices,GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,3*sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    // زمین برفی
    Ground ground;
    ground.Position = glm::vec3(0.0f,0.0f,0.0f);
    ground.Scale = glm::vec3(50.0f,1.0f,50.0f);

    // چند درخت کریسمس
    std::vector<ChristmasTree> trees;
    trees.push_back({glm::vec3(-10.0f,0.0f,-10.0f),3.0f,1.0f});
    trees.push_back({glm::vec3(8.0f,0.0f,-12.0f),4.0f,1.2f});
    trees.push_back({glm::vec3(5.0f,0.0f,5.0f),2.5f,0.8f});

    // چند خانه چوبی
    std::vector<WoodenHouse> houses;
    houses.push_back({glm::vec3(-15.0f,0.0f,10.0f),glm::vec3(3.0f,3.0f,3.0f)});
    houses.push_back({glm::vec3(12.0f,0.0f,-8.0f),glm::vec3(4.0f,3.5f,3.0f)});

    // ذرات انفجار
    const int MAX_PARTICLES = 1200;
    std::vector<Particle> particles(MAX_PARTICLES);
    glm::vec3 explosionOrigin(0.0f,0.0f,0.0f);
    const float explosionRadius = 3.0f;

    for(auto& p: particles){
        float x = ((rand()%100)/100.0f - 0.5f)*explosionRadius*2.0f;
        float y = ((rand()%100)/100.0f)*2.0f;
        float z = ((rand()%100)/100.0f - 0.5f)*explosionRadius*2.0f;
        p.Position = explosionOrigin + glm::vec3(x,y,z);

        float speedFactor = ((rand()%100)/100.0f) * 8.0f;
        float angle = ((rand()%360)/180.0f)*3.14159f;
        float upSpeed = ((rand()%100)/100.0f)*3.0f + 1.0f;
        float sideSpeed = speedFactor * 0.5f;
        p.Velocity = glm::vec3(sin(angle)*sideSpeed, upSpeed, cos(angle)*sideSpeed);

        // رنگ تصادفی اولیه
        p.Color = glm::vec4(
            static_cast<float>(rand())/RAND_MAX,
            static_cast<float>(rand())/RAND_MAX,
            static_cast<float>(rand())/RAND_MAX,
            1.0f
        );

        p.Life = ((rand()%100)/100.0f)*20.0f + 20.0f;
    }

    glm::mat4 projection = glm::perspective(glm::radians(45.0f),1920.0f/1080.0f,0.1f,200.0f);
    glm::mat4 view = glm::lookAt(glm::vec3(0,15,50), glm::vec3(0,5,0), glm::vec3(0,1,0));

    while(!glfwWindowShouldClose(window)){
        glClearColor(0.0f,0.0f,0.0f,1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);

        // رندر زمین
        glm::mat4 model = glm::translate(glm::mat4(1.0f), ground.Position);
        model = glm::scale(model, ground.Scale);
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram,"model"),1,GL_FALSE,glm::value_ptr(model));
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram,"view"),1,GL_FALSE,glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram,"projection"),1,GL_FALSE,glm::value_ptr(projection));
        glUniform4f(glGetUniformLocation(shaderProgram,"objectColor"),0.9f,0.9f,1.0f,1.0f); // سفید
        glDrawElements(GL_TRIANGLES,6,GL_UNSIGNED_INT,0);

        // رندر درخت‌ها
        // for(auto& tree: trees){
        //     glm::mat4 model = glm::translate(glm::mat4(1.0f), tree.Position);
        //     model = glm::scale(model, glm::vec3(tree.Radius, tree.Height, tree.Radius));
        //     glUniformMatrix4fv(glGetUniformLocation(shaderProgram,"model"),1,GL_FALSE,glm::value_ptr(model));
        //     glUniform4f(glGetUniformLocation(shaderProgram,"objectColor"),0.0f,0.5f,0.0f,1.0f); // سبز
        //     glDrawElements(GL_TRIANGLES,6,GL_UNSIGNED_INT,0);
        // }

        // رندر خانه‌ها
        // for(auto& house: houses){
        //     glm::mat4 model = glm::translate(glm::mat4(1.0f), house.Position);
        //     model = glm::scale(model, house.Scale);
        //     glUniformMatrix4fv(glGetUniformLocation(shaderProgram,"model"),1,GL_FALSE,glm::value_ptr(model));
        //     glUniform4f(glGetUniformLocation(shaderProgram,"objectColor"),0.6f,0.3f,0.0f,1.0f); // قهوه‌ای
        //     glDrawElements(GL_TRIANGLES,6,GL_UNSIGNED_INT,0);
        // }

        // رندر ذرات انفجار
        for(auto& p: particles){
            if(p.Life>0.0f){
                float t = 1.0f - (p.Life/40.0f);
                glm::vec4 targetColor;
                if(t<0.3f)
                    targetColor = glm::vec4(1.0f,1.0f,1.0f,1.0f);
                else if(t<0.7f)
                    targetColor = glm::vec4(1.0f,0.5f,0.0f,0.9f);
                else
                    targetColor = glm::vec4(0.5f,0.5f,0.5f,0.7f);
                p.Color = lerpColor(p.Color,targetColor,0.01f);

                glm::mat4 model = glm::translate(glm::mat4(1.0f), p.Position);
                model = glm::scale(model, glm::vec3(0.3f)); // اندازه ذره
                glUniformMatrix4fv(glGetUniformLocation(shaderProgram,"model"),1,GL_FALSE,glm::value_ptr(model));
                glUniform4fv(glGetUniformLocation(shaderProgram,"objectColor"),1,glm::value_ptr(p.Color));
                glDrawElements(GL_TRIANGLES,6,GL_UNSIGNED_INT,0);

                // آپدیت Slow Motion
                p.Position += p.Velocity * 0.008f;
                p.Velocity.y -= 0.0002f;
                p.Life -= 0.01f;
                p.Color.a = p.Life/40.0f;

                // انفجار بی‌پایان
                if(p.Life <= 0.0f){
                    float x = ((rand()%100)/100.0f - 0.5f)*explosionRadius*2.0f;
                    float y = ((rand()%100)/100.0f)*2.0f;
                    float z = ((rand()%100)/100.0f - 0.5f)*explosionRadius*2.0f;
                    p.Position = explosionOrigin + glm::vec3(x,y,z);
                    float speedFactor = ((rand()%100)/100.0f) * 8.0f;
                    float angle = ((rand()%360)/180.0f)*3.14159f;
                    float upSpeed = ((rand()%100)/100.0f)*3.0f + 1.0f;
                    float sideSpeed = speedFactor * 0.5f;
                    p.Velocity = glm::vec3(sin(angle)*sideSpeed, upSpeed, cos(angle)*sideSpeed);

                    // رنگ تصادفی جدید هنگام ریست
                    p.Color = glm::vec4(
                        static_cast<float>(rand())/RAND_MAX,
                        static_cast<float>(rand())/RAND_MAX,
                        static_cast<float>(rand())/RAND_MAX,
                        1.0f
                    );
                    p.Life = ((rand()%100)/100.0f)*20.0f + 20.0f;
                }
            }
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1,&VAO);
    glDeleteBuffers(1,&VBO);
    glDeleteBuffers(1,&EBO);
    glfwTerminate();
    return 0;
}
