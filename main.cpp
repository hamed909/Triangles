#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

using namespace std;
void window_resize(GLFWwindow *window , int width , int height){
    glViewport(0 , 0 , width , height);
}
const char *shader_code = 
"#version 330 core\n"
"layout(location = 0) in vec3 aPos;\n"
"void main(){\n"
"gl_Position = vec4(aPos.x , aPos.y , aPos.z , 1.0);}\0";

const char *fragment_code = 
"#version 330 core\n"
"out vec4 FragColor;\n"
"void main()\n"
"{FragColor = vec4(1.0f, 0.235f, 0.24f, 1.0f);}\0";

int main()
{
    if (!glfwInit()){
        cout<<"GLFW cannot be initialize!\n";
        return -1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR , 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR , 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE , GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow *window = glfwCreateWindow(1920 , 1080 , "tringle" , NULL , NULL);
    if (!window){
        cout<<"we cannot display this window!\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
        cout<<"we cannot initialze glad library\n";
        glfwTerminate();
        return -1;
    }
    glViewport(0 , 0 , 1920 , 1080);
    glfwSetFramebufferSizeCallback(window , window_resize);

float vertex_1[] = {
    -0.5f,  0.5f, 0.0f,
     -0.01f,  0.0f, 0.0f,
    -0.5f,  0.0f, 0.0f,

    0.5f,  0.5f, 0.0f,  
     0.01f,  0.0f, 0.0f,   
     0.5f,  0.0f, 0.0f,

    0.5f, -0.5f, 0.0f,   
     0.01f,  0.0f, 0.0f,  
     0.5f,  0.0f, 0.0f,

     -0.5f, -0.5f, 0.0f, 
     -0.01f,  0.0f, 0.0f, 
    -0.5f,  0.0f, 0.0f,

    0.0f , 0.01f , 0.0f,
    0.4802f , 0.5f , 0.0f,
    -0.4802f , 0.5f , 0.0f,
    
     0.0f , -0.01f , 0.0f,
    0.4802f , -0.5f , 0.0f,
    -0.4802f , -0.5f , 0.0f,

};

    unsigned int vertex_shader_ID = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex_shader_ID , 1 , &shader_code , NULL);
    glCompileShader(vertex_shader_ID);

    unsigned int fragment_shader_ID;
    fragment_shader_ID = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment_shader_ID , 1 , &fragment_code , NULL);
    glCompileShader(fragment_shader_ID);

    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram , vertex_shader_ID);
    glAttachShader(shaderProgram , fragment_shader_ID);
    glLinkProgram(shaderProgram);
    glDeleteShader(vertex_shader_ID);
    glDeleteShader(fragment_shader_ID);



    unsigned int VBO_1;
    glGenBuffers(1 , &VBO_1);
    glBindBuffer(GL_ARRAY_BUFFER , VBO_1);
    glBufferData(GL_ARRAY_BUFFER , sizeof(vertex_1) , vertex_1 , GL_STATIC_DRAW);
    
    unsigned int VAO_1;
    glGenVertexArrays(1 , &VAO_1);
    glBindVertexArray(VAO_1);
    glVertexAttribPointer(0 , 3 , GL_FLOAT , GL_FALSE , 3 * sizeof(float) , (void *)0);
    glEnableVertexAttribArray(0);


    while(!glfwWindowShouldClose(window)){
        
        glClearColor(0.0f , 0.0f , 0.0f , 0.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);


        glBindVertexArray(VAO_1);
        glDrawArrays(GL_TRIANGLES , 0 , 18);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    
    return 0;
}