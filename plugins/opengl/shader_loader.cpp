#include "shader_loader.h"

GLuint ShaderLoader::read_and_compile_shader(GLuint shaderProgram,const char* shader_src,GLenum shader_type) {
    std::string line,text;
    std::ifstream in(shader_src);
    while(std::getline(in, line)) {
        text += line + "\n";
    }

    const char* data = text.c_str();

    GLuint shader = glCreateShader(shader_type);
    glShaderSource(shader, 1, &data, NULL);
    glCompileShader(shader);

    int  success;
    char infoLog[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if(!success) {
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::"<< ((shader_type == GL_VERTEX_SHADER) ? "VERTEX" : "FRAGMENT") <<"::COMPILATION_FAILED:\n" << infoLog << "\n";
    }

    glAttachShader(shaderProgram, shader);

    return shader;
}

void ShaderLoader::load_shader_program(const char* vertex_shader_src,const char* fragment_shader_src,const char* shader_name) {
    SHADERPROGRAMS *shader_programs = ecs_get_resource<SHADERPROGRAMS>();

    GLuint shaderProgram = glCreateProgram();
    
    GLuint vertex_shader = read_and_compile_shader(shaderProgram,vertex_shader_src,GL_VERTEX_SHADER);
    GLuint fragment_shader = read_and_compile_shader(shaderProgram,fragment_shader_src,GL_FRAGMENT_SHADER);

    int  success;
    char infoLog[512];
    glLinkProgram(shaderProgram);
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if(!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "ERROR::SHADERPROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }
    
    shader_programs->shader_program_map.insert({shader_name,shaderProgram});
    
    shader_programs->select_program(shader_name);
    
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);
    std::cout << shader_name << ": Loaded successfully\n";
}

void ShaderLoader::load_shader_basic() {
    SHADERPROGRAMS *shader_programs = ecs_get_resource<SHADERPROGRAMS>();

    const char *vertexShaderSource = "#version 330 core\n"
        "layout (location = 0) in vec3 aPos;\n"
        "void main()\n"
        "{\n"
        "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
        "}\0";

    const char *fragmentShaderSource = "#version 330 core\n"
        "out vec4 FragColor;\n"
        "void main()\n"
        "{\n"
        "   FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
        "}\0";

    unsigned int vertexShader;
    vertexShader = glCreateShader(GL_VERTEX_SHADER);

    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    int  success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);

    if(!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    unsigned int fragmentShader;
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if(!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    GLuint shaderProgram = glCreateProgram();

    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if(!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "ERROR::SHADERPROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }

    shader_programs->shader_program_map.insert({"Base Shader",shaderProgram});
    shader_programs->select_program("Base Shader");

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}