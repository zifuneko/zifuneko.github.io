import qrcode
url = "open://inputmethod.iflytek.com"
img = qrcode.make(url)
img.save("qrcode.png")
