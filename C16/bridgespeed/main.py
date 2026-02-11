from arduino.app_utils import *
list=[]
for i in range(100):
    list.append(i)

def loop():
    Bridge.call("getArray",bytes(list),len(list))

App.run(user_loop=loop)