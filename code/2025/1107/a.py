import gradio as gr

# 1. 定义你的核心处理函数
def translate_english_to_chinese(text):
    # 这里只是一个简单的演示，实际应用中你会在这里调用你的模型
    word_dict = {"hello": "你好", "world": "世界"}
    translation = " ".join([word_dict.get(word, word) for word in text.lower().split()])
    return translation

# 2. 创建 Gradio 界面
demo = gr.Interface(
    fn=translate_english_to_chinese,  # 要封装的函数
    inputs=gr.Textbox(lines=2, placeholder="输入英文句子..."),  # 输入组件：文本框
    outputs="text"  # 输出组件：也是文本框
)

# 3. 启动界面
demo.launch()