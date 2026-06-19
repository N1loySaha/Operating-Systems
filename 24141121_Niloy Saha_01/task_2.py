from OpenGL.GL import *
from OpenGL.GLUT import *
from OpenGL.GLU import *
import math
import random


points = []
speed = 1.0
frozen = False
blink = False
width, height = 800, 600


class Point:
    def __init__(self, x, y, dx, dy, color):
        self.x = x
        self.y = y
        self.dx = dx
        self.dy = dy
        self.color = color
        self.blink_state = True


def display():
    glClear(GL_COLOR_BUFFER_BIT)
    glLoadIdentity()
    
    for point in points:
        if point.blink_state or not blink:
            glColor3f(*point.color)
            glBegin(GL_QUADS)
            glVertex2f(point.x - 5, point.y - 5)
            glVertex2f(point.x + 5, point.y - 5)
            glVertex2f(point.x + 5, point.y + 5)
            glVertex2f(point.x - 5, point.y + 5)
            glEnd()
    
    glutSwapBuffers()


def update(value):
    if not frozen:
        for point in points:
            point.x += point.dx * speed
            point.y += point.dy * speed

            
            if point.x <= 5 or point.x >= width - 5:
                point.dx *= -1
            if point.y <= 5 or point.y >= height - 5:
                point.dy *= -1

    glutPostRedisplay()
    glutTimerFunc(16, update, 0)





def get_random_color():
    return [random.random(), random.random(), random.random()]


def get_random_direction():
    angle = random.uniform(0, 2 * math.pi)
    return math.cos(angle), math.sin(angle)




def blink_points(value):
    if blink and not frozen:
        for point in points:
            point.blink_state = not point.blink_state
    glutTimerFunc(200, blink_points, 0)


def keyboard(key, x, y):
    global speed, frozen, blink

    if key == b'\x1b':  
        glutLeaveMainLoop()
    elif key == b' ':
        frozen = not frozen
    elif key == b'\x00':
        if x == 72:  
            speed += 5
        elif x == 80:  
            speed = max(0.1, speed - 5)


def special_keyboard(key, x, y):
    global speed
    if key == GLUT_KEY_UP:
        speed += 0.1
    elif key == GLUT_KEY_DOWN:
        speed = max(0.1, speed - 0.1)


def mouse(button, state, x, y):
    global blink

    if state == GLUT_DOWN:
        if button == GLUT_RIGHT_BUTTON:
            dx, dy = get_random_direction()
            color = get_random_color()
            points.append(Point(x, height - y, dx, dy, color))
        elif button == GLUT_LEFT_BUTTON:
            blink = not blink


def main():
    glutInit()
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB)
    glutInitWindowSize(width, height)
    glutInitWindowPosition(100, 100)
    glutCreateWindow(b"Interactive Box")

    glClearColor(0.0, 0.0, 0.0, 1.0)
    glMatrixMode(GL_PROJECTION)
    glLoadIdentity()
    gluOrtho2D(0, width, 0, height)
    glMatrixMode(GL_MODELVIEW)
    
    glutDisplayFunc(display)
    glutTimerFunc(16, update, 0)
    glutTimerFunc(500, blink_points, 0)
    glutKeyboardFunc(keyboard)
    glutSpecialFunc(special_keyboard)
    glutMouseFunc(mouse)

    glutMainLoop()

if __name__ == "__main__":
    main()
