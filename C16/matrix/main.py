from arduino.app_utils import *

Bridge.call("printLED", "Core Is Critical")
def loop():
    pass 

App.run(user_loop=loop)