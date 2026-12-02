#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

// vertexShaderSource is not the string. It's a pointer to the first character. The characters live elsewhere, and the string runs until the first '\0'.
const char* vertexShaderSource = "#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"void main()\n"
"{\n"
"   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
"}\0";

const char* fragmentShaderSource = "#version 330 core\n"
"out vec4 FragColor;\n"
"void main()\n"
"{\n"
"	FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
"}\0";

unsigned int shaderProgram;
// VAO - Vertex Array Object
// it stores:
//   Calls to glEnableVertexAttribArray or glDisableVertexAttribArray.
//   Vertex attribute configurations via glVertexAttribPointer.
//   Vertex buffer objects associated with vertex attributes by calls to glVertexAttribPointer.
unsigned int VAO;
// VBO - vertex buffer object --> we use them to send a large number of data to the GPU
unsigned int VBO;
// An EBO is a buffer, just like VBO,
// that stores indices that OpenGL uses to decide what vertices to draw. This is called indexed drawing.
unsigned int EBO;

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);
void prepareShaders();
void prepareTriangleShaders();
void prepareRectangleShaders();
void drawTriangle();
void drawRectangle();

int main() {
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(800, 600, "OpenGL Window", NULL, NULL); // window size
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}

	glViewport(0, 0, 800, 600);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback); // without this the image would be streched when resizing the window

	prepareShaders();
	//prepareTriangleShaders();
	prepareRectangleShaders();

	// the render loop
	while (!glfwWindowShouldClose(window)) // checks if  GLFW has been instructed to close
	{
		// input
		processInput(window);

		// rendering commands
		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		//drawTriangle();
		//drawRectangle();

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
	glDeleteProgram(shaderProgram);

	glfwTerminate();
	return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) // change the viewport size on window resize
{
	glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
}

void prepareShaders() {
	int  success;
	char infoLog[512];
	unsigned int vertexShader;
	vertexShader = glCreateShader(GL_VERTEX_SHADER);

	// &vertexShaderSource has type const char**: a pointer to a string, which acts as an array of one string.
	glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
	glCompileShader(vertexShader);
	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success); // checks if the compilation was successfull

	if (!success)
	{
		glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
	}

	unsigned int fragmentShader;
	fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
	glCompileShader(fragmentShader);
	glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success); // checks if the compilation was successfull

	if (!success)
	{
		glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
	}

	// A shader program object is the final linked version of multiple shaders combined
	shaderProgram = glCreateProgram();

	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);
	glLinkProgram(shaderProgram);

	glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
	if (!success)
	{
		glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
		std::cout << "ERROR::LINKING_FAILED" << infoLog << std::endl;
	}

	// delete the shader objects once we've linked them into the program object, we no longer need them anymore
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
}

void prepareTriangleShaders()
{
	// OpenGL only processes 3D coordinates when they're in a specific range between -1.0 and 1.0 on all 3 axes
	float vertices[] = {
	-0.5f, -0.5f, 0.0f,
	 0.5f, -0.5f, 0.0f,
	 0.0f,  0.5f, 0.0f
	};

	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	// glGenBuffers asks OpenGL to create names (integer IDs) for buffer objects and hand them back to you.
	// It doesn't allocate any actual storage yet. It just reserves handles you can use later.
	// 1 is the number of buffer names generated, &VBO is a pointer to a GLuint where OpenGL writes the generated names
	glGenBuffers(1, &VBO);
	//From this point on any buffer calls we make, will be used to configure the currently bound buffer VBO
	/*
	GL_STREAM_DRAW: the data is set only once and used by the GPU at most a few times.
	GL_STATIC_DRAW: the data is set only once and used many times.
	GL_DYNAMIC_DRAW: the data is changed a lot and used many times.
	*/
	glBindBuffer(GL_ARRAY_BUFFER, VBO); // GL_ARRAY_BUFFER --> vertex buffer
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW); // copy buffer data to currently bound buffer


	// OpenGL does not yet know how it should interpret the vertex data in memory and
	// how it should connect the vertex data to the vertex shader's attributes

	// The position data is stored as 32-bit (4 byte) floating point values.
	// Each position is composed of 3 of those values.
	// There is no space(or other values) between each set of 3 values.The values are tightly packed in the array.
	// The first value in the data is at the beginning of the buffer.

	// 0 - layout (location = 0)
	// 3 - the size of an attribute - vec3 has 3 values
	// GL_FALSE - do we want the data to be normalized --> 0 - 1
	// 3 * sizeof(float) - stride, the space between consecutive vertex attributes
	// each attribute is located after 3 floats
	// (void*) 0 offset of where the position data begins in the buffer --> here is at the start
	// the parameter type is void*, that is why we need to cast it
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0); // 0 - layout (location = 0)

	// unbinding
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}

void prepareRectangleShaders()
{
	/*
	float vertices[] = {
		// first triangle
		 0.5f,  0.5f, 0.0f,  // top right
		 0.5f, -0.5f, 0.0f,  // bottom right
		-0.5f,  0.5f, 0.0f,  // top left
		// second triangle
		 0.5f, -0.5f, 0.0f,  // bottom right
		-0.5f, -0.5f, 0.0f,  // bottom left
		-0.5f,  0.5f, 0.0f   // top left
	};
	instead of overlapping vertices we can use EBO
	*/
	float vertices[] = {
		 0.5f,  0.5f, 0.0f,  // top right
		 0.5f, -0.5f, 0.0f,  // bottom right
		-0.5f, -0.5f, 0.0f,  // bottom left
		-0.5f,  0.5f, 0.0f   // top left 
	};
	unsigned int indices[] = {
		0, 1, 3,   // first triangle
		1, 2, 3    // second triangle
	};

	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	// glGenBuffers asks OpenGL to create names (integer IDs) for buffer objects and hand them back to you.
	// It doesn't allocate any actual storage yet. It just reserves handles you can use later.
	// 1 is the number of buffer names generated, &VBO is a pointer to a GLuint where OpenGL writes the generated names
	glGenBuffers(1, &VBO);
	//From this point on any buffer calls we make, will be used to configure the currently bound buffer VBO
	glBindBuffer(GL_ARRAY_BUFFER, VBO); // GL_ARRAY_BUFFER --> vertex buffer
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW); // copy buffer data to currently bound buffer
	/*
	GL_STREAM_DRAW: the data is set only once and used by the GPU at most a few times.
	GL_STATIC_DRAW: the data is set only once and used many times.
	GL_DYNAMIC_DRAW: the data is changed a lot and used many times.
	*/

	glGenBuffers(1, &EBO);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	// OpenGL does not yet know how it should interpret the vertex data in memory and
	// how it should connect the vertex data to the vertex shader's attributes

	// The position data is stored as 32-bit (4 byte) floating point values.
	// Each position is composed of 3 of those values.
	// There is no space(or other values) between each set of 3 values.The values are tightly packed in the array.
	// The first value in the data is at the beginning of the buffer.

	// 0 - layout (location = 0)
	// 3 - the size of an attribute - vec3 has 3 values
	// GL_FALSE - do we want the data to be normalized --> 0 - 1
	// 3 * sizeof(float) - stride, the space between consecutive vertex attributes
	// each attribute is located after 3 floats
	// (void*) 0 offset of where the position data begins in the buffer --> here is at the start
	// the parameter type is void*, that is why we need to cast it
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0); // 0 - layout (location = 0)

	// unbinding
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}

void drawTriangle()
{
	// Every shader and rendering call after glUseProgram will now use this program objec
	glUseProgram(shaderProgram);
	glBindVertexArray(VAO);
	// GL_TRIANGLES - primitve type
	// 0 - starting index of the vertex array we'd like to draw
	// 3 - how many vertices we want to draw
	glDrawArrays(GL_TRIANGLES, 0, 3);
	glBindVertexArray(0);
}

void drawRectangle()
{
	// Every shader and rendering call after glUseProgram will now use this program objec
	glUseProgram(shaderProgram);
	glBindVertexArray(VAO);
	// GL_TRIANGLES - primitve type
	// 0 - starting index of the vertex array we'd like to draw
	// 3 - how many vertices we want to draw
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}