from OpenGL.GL import *
from OpenGL.GLUT import *
from OpenGL.GLU import *
import random

# Initial rain properties
rain_speed = 2
rain_direction = 0  # 0 means straight down, negative for left, positive for right
rain_drops = [(random.randint(0, 500), random.randint(0, 500)) for _ in range(100)]

# Initial background color
background_color = [0.0, 0.0, 0.0]  # Start with dark color 

def draw_house():
    # Draw house base
    glColor3f(0.0, 1.0, 0.0)  # green color
    glBegin(GL_TRIANGLES)
    glVertex2f(140, 200)
    glVertex2f(360, 200)
    glVertex2f(250, 300)
    glEnd()
    
    glColor3f(1.0, 0.5, 0.0)  # Orange color for the walls
    glBegin(GL_QUADS)
    glVertex2f(150, 200)
    glVertex2f(350, 200)
    glVertex2f(350, 100)
    glVertex2f(150, 100)
    glEnd()
    
    # Draw door
    glColor3f(0.5, 0.35, 0.05)  # Brown color
    glBegin(GL_QUADS)
    glVertex2f(180, 100)
    glVertex2f(220, 100)
    glVertex2f(220, 160)
    glVertex2f(180, 160)
    glEnd()
    
    # Draw door lock
    glColor3f(0.0, 0.0, 0.0)  # Black color
    glPointSize(5)
    glBegin(GL_POINTS)
    glVertex2f(215, 130)
    glEnd()
    
    # Draw window with four compartments
    glColor3f(0.0, 1.0, 1.0)  # Cyan color
    glBegin(GL_LINES)
    glVertex2f(280, 180)
    glVertex2f(280, 140)
    glVertex2f(320, 180)
    glVertex2f(320, 140)
    glVertex2f(280, 180)
    glVertex2f(320, 180)
    glVertex2f(280, 140)
    glVertex2f(320, 140)
    glVertex2f(300, 180)
    glVertex2f(300, 140)
    glVertex2f(280, 160)
    glVertex2f(320, 160)
    glEnd()

    # Draw blue triangle on the roof
    glColor3f(0.0, 0.0, 1.0)  
    glBegin(GL_TRIANGLES)
    glVertex2f(180, 220)
    glVertex2f(320, 220)
    glVertex2f(250, 280)
    glEnd()

def draw_rain():
    glColor3f(0.0, 0.0, 1.0)  # Blue color for rain
    glBegin(GL_LINES)
    for drop in rain_drops:
        glVertex2f(drop[0], drop[1])
        glVertex2f(drop[0], drop[1] - 10)  # Small line for rain
    glEnd()

def update_rain():
    global rain_drops
    new_rain_drops = []
    for drop in rain_drops:
        new_x = drop[0] + rain_direction
        new_y = drop[1] - rain_speed
        
        # Ensure the rain only falls outside the house or restarts when it touches the roof
        if (150 <= new_x <= 350 and new_y <= 300):
            # Restart raindrop if it touches the house roof
            new_y = random.randint(400, 500)
            new_x = random.randint(100, 400)
        elif new_y < 200:
            # Restart raindrop if it falls below the screen
            new_y = 500
            new_x = random.randint(100, 400)
        
        new_rain_drops.append((new_x, new_y))
    
    rain_drops = new_rain_drops
    glutPostRedisplay()

def change_rain_direction(key, x, y):
    global rain_direction
    if key == GLUT_KEY_LEFT:
        rain_direction -= 1
    elif key == GLUT_KEY_RIGHT:
        rain_direction += 1

def change_background_color(key, x, y):
    global background_color
    if key == b'd':  # Day
        background_color = [1.0, 1.0, 1.0]
    elif key == b'n':  # Night
        background_color = [0.0, 0.0, 0.0]

def showScreen():
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT)
    glClearColor(*background_color, 1.0)
    glLoadIdentity()
    iterate()
    draw_house()
    draw_rain()
    glutSwapBuffers()

def iterate():
    glViewport(0, 0, 500, 500)
    glMatrixMode(GL_PROJECTION)
    glLoadIdentity()
    glOrtho(0.0, 500, 0.0, 500, 0.0, 1.0)
    glMatrixMode(GL_MODELVIEW)
    glLoadIdentity()

def timer(value):
    update_rain()
    glutTimerFunc(50, timer, 0)

glutInit()
glutInitDisplayMode(GLUT_RGBA)
glutInitWindowSize(500, 500)
glutInitWindowPosition(0, 0)
wind = glutCreateWindow(b"OpenGL House with Rain")
glutDisplayFunc(showScreen)
glutSpecialFunc(change_rain_direction)
glutKeyboardFunc(change_background_color)
glutTimerFunc(50, timer, 0)

glutMainLoop()
