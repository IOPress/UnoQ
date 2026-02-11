from arduino.app_utils import *

Bridge.call("getInt", 234)
Bridge.call("getFloat",3.14159)
Bridge.call("getString","Hello World")
list=[1,2,3,4]
Bridge.call("getArray",bytes(list),len(list))

def loop():
    pass  

App.run(user_loop=loop)