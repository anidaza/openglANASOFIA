#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

const char* vertexShaderSource = "#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"void main()\n"
"{\n"
"   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
"}\0";
//Fragment Shader source code
const char* fragmentShaderSource = "#version 330 core\n"
"out vec4 FragColor;\n"
"void main()\n"
"{\n"
"   FragColor = vec4(0.8f, 0.3f, 0.02f, 1.0f);\n"
"}\n\0";



int main() {
	glfwInit();//INICIALIZAR FUNCION
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); //VERSIÓN OPEN GL
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);//PERFIL CORE O COMPATIBILITY

	GLfloat vertices[] =
	{
		-0.5f, -0.5f * float(sqrt(3)) / 3, 0.0f, // esquina baja izquierda
		0.5f, -0.5f * float(sqrt(3)) / 3, 0.0f, // esquina baja derecha
		0.0f, 0.5f * float(sqrt(3)) * 2 / 3, 0.0f // Esquina arriba punta
	};

	GLFWwindow* window = glfwCreateWindow(800, 800, "Ventana", NULL, NULL);//5 PARÁMETROS FUNCIÓN CREAR VENTANA ANCHO, ALTO, NOMBRE... 

	if (window == NULL){//SI LA VENTANA FALLA EN CREAR 
		std::cout << "ERROR AL CREAR LA VENTANA GLFW" << std::endl;
		glfwTerminate();//FINALIZA LA FUNCIÓN 
		return -1;
	}
	glfwMakeContextCurrent(window);//Se crea la ventana partiendo del contexto actual 

	gladLoadGL();//Cargar las operaciones necesarias de openGL
	glViewport(0, 0, 800, 800);//area que se quiere renderizar en openGl

	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
	//Une la fuente Vertex Shader al objeto Vertex Shader
	glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
	// Compile the Vertex Shader 
	glCompileShader(vertexShader);

	GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	//Une la fuente Fragment Shader al objeto Fragment Shader
	glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
	// Compila
	glCompileShader(fragmentShader);

	GLuint shaderProgram = glCreateProgram();
	//Adjunta el Vertex y Fragment Shaders al Shader Program
	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);
	// Link todos los shaders en el Shader Program
	glLinkProgram(shaderProgram);

	//Eliminalos objetos Vertex y Fragment Shader 
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);


	GLuint VAO, VBO;

	//Generar el VAO y VBO con solo 1 objeto cada uno
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glBindVertexArray(VAO);

	//Vincular la VBO especificando que es una GL_ARRAY_BUFFER
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	// Introducir los vertices en el VBO
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);


	glClearColor(0.07f, 0.13f, 0.17f, 1.0f);//red,green,blue,transparency(alpha)
	glClear(GL_COLOR_BUFFER_BIT);//Limpiar el buffer anterior y aplicar el color de arriba
	glfwSwapBuffers(window);//swap intercambio del buffer de atras con el del frente

	while (!glfwWindowShouldClose(window)) {//La ventana no se cierra automáticamente 
		glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		glUseProgram(shaderProgram);
		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 3);
		glfwSwapBuffers(window);
		glfwPollEvents(); 
	}

	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteProgram(shaderProgram);

	glfwDestroyWindow(window);
	glfwTerminate();//FINALIZA LA FUNCIÓN 
	return 0;
}
