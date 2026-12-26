import pyautogui as pag
from time import sleep, time

pag.PAUSE = 0
def mouse():
    b = input('请问需要点击多少下？')
    b = int(b)
    c = input('点击左键还是右键？\n左键请输入0，右键输入1：')
    c = int(c)
    timer = float(input('间隔时间：'))
    print('请注意：您需要在10秒内将鼠标移动到需要连点的地方，然后不要动，等待开始快速连点。')
    sleep(10)
    print('开始点击！')
    x, y = pag.position()
    d = 'left'
    if c:
        d = 'right'
    e = time()
    for i in range(0, b):
        pag.click(x, y, button=d)
        sleep(timer)
    f = time() - e
    input('完成。用时%f秒。' % f)


def key():
    print('请在以下支持的按键中挑选点需要的键。')
    for i in pag.KEYBOARD_KEYS:
        print(r'%s' % i, end=' ')
    b = input('\n请输入您需要快速输入的字符：')
    if b in pag.KEYBOARD_KEYS:
        c = input('请输入您需要多少次输入：')
        c = int(c)
        print('请注意，您需要在10秒内切换到需要输入的窗口。')
        sleep(10)
        print('开始工作！')
        e = time()
        for i in range(0, c):
            pag.press(b)
            sleep(0.15)
        f = time() - e
        input('完成。用时%f秒。' % f)
    else:
        input('输入的字符不属于支持字符，请修改。')


try:
    a = input('输入您需要的服务（数字）：\n1:快速连点\n2:快速输入\n>>> ')
    a = int(a)
    if a == 1:
        mouse()
    elif a == 2:
        key()
    else:
        input('不好意思，没有找到您需要的服务。\n')
except Exception as e:
    print('错误；\n', e)
