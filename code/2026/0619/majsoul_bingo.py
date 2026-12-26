import json
import random
from collections import defaultdict

# 总和保持为 25
TARGET_COUNTS: dict[str, int] = {
    "S+": 0,
    "S": 1,
    "A": 1,
    "B": 5,
    "C": 11,
    "D": 7,
}

SEED: int | None = None

# 规则列表：每行一条，直接注释掉某行即可关闭
RULES: list[tuple[str, str]] = [
    ("三杠子", "S+"),
    ("天和", "S+"),
    ("地和", "S+"),
    ("字一色", "S+"),
    ("绿一色", "S+"),
    ("清老头", "S+"),
    ("四杠子", "S+"),
    ("九莲宝灯", "S+"),
    ("纯正九莲宝灯", "S+"),
    ("四暗刻单骑", "S+"),
    ("国士无双十三面", "S+"),
    ("大四喜", "S+"),
    ("小四喜", "S+"),
    ("大三元", "S"),
    ("二杯口", "S"),
    ("三色同刻", "S"),
    ("四暗刻", "S"),
    ("国士无双", "S"),
    ("枪杠", "S"),
    ("混老头", "S"),
    ("小三元", "S"),
    ("两立直", "A"),
    ("纯全带幺九", "A"),
    ("岭上开花", "A"),
    ("海底摸月", "A"),
    ("河底捞鱼", "A"),
    ("三暗刻", "A"),
    ("清一色", "A"),
    ("混全带幺九", "B"),
    ("一气通贯", "B"),
    ("七对子", "B"),
    ("对对和", "B"),
    ("三色同顺", "B"),
    ("一杯口", "B"),

    ("役牌 中", "C"),
    ("役牌 白", "C"),
    ("役牌 发", "C"),

    ("役牌:门风牌", "C"),
    ("一发", "C"),

    ("门前清自摸和", "D"),
    ("平和", "D"),
    ("断幺九", "D"),

    ("立直", "D"),

    ("满贯", "D"),
    ("跳满", "C"),
    ("倍满", "B"),
    ("三倍满", "A"),
    ("役满", "S"),

    ("宝牌*1", "D"),
    ("宝牌*2", "D"),
    ("宝牌*3", "C"),
    ("宝牌*4", "C"),
    ("宝牌*5", "B"),
    ("宝牌*6", "B"),
    ("宝牌*7", "A"),
    ("宝牌*8", "A"),
    ("宝牌*9", "A"),
    ("宝牌*10", "S"),
    ("宝牌*11", "S"),
    ("宝牌*12", "S"),
    ("宝牌*13", "S+"),
    ("宝牌*14", "S+"),
    ("宝牌*15", "S+"),
    ("宝牌*16", "S+"),

    ("累计役满", "S"),

    ("四杠散了", "S"),
    ("九种九牌", "A"),
    ("四家立直", "A"), # 三麻不可
    ("流局满贯", "S"),

    # ("连庄", "C"),
    ("燕返", "B"),
    ("杠振", "B"),
    ("十二落抬", "C"),
    ("五门齐", "B"),
    ("三连刻", "A"),
    ("一色三顺", "A"),
    ("一筒摸月", "S"),
    ("九筒捞鱼", "S"),
    ("人和", "S+"),
    ("大数邻", "S+"),
    ("大车轮", "S+"),
    ("大竹林", "S+"),
    ("石上三年", "S+"),
    ("大七星", "S+"),

    ("役牌:场风牌(东)", "C"),
    ("役牌:场风牌(南)", "C"),
    ("役牌:场风牌(西)", "A"),
    ("连风", "B"),

    ("翻盘(荣和第一名)", "B"),
    ("包牌", "S"),
    ("一炮双响", "A"),
    ("一炮三响", "S+"),

    ("缺一门", "D"),
    ("无字", "D"),

    ("混一色(m)", "B"),
    # ("混一色(m)(三麻)", "A"),
    ("混一色(p)", "B"),
    ("混一色(s)", "B"),

    ("一番", "C"),

    ("里宝牌*1", "C"),
    ("里宝牌*2", "C"),
    ("里宝牌*3", "B"),
    ("里宝牌*4", "B"),
    ("里宝牌*5", "A"),
    ("里宝牌*6", "A"),
    ("里宝牌*7", "A"),
    ("里宝牌*8", "S"),
    ("里宝牌*9", "S"),
    ("里宝牌*10", "S"),
    ("里宝牌*11", "S+"),
    ("里宝牌*12", "S+"),
    ("里宝牌*13", "S+"),
    ("里宝牌*14", "S+"),
    ("里宝牌*15", "S+"),
    ("里宝牌*16", "S+"),

    ("红宝牌*1", "D"),
    ("红宝牌*2", "B"),
    ("红宝牌*3", "A"),

    # 三麻
    # ("北宝牌*1", "D"),
    # ("北宝牌*2", "C"),
    # ("北宝牌*3", "B"),
    # ("北宝牌*4", "A"),

    ("明杠", "C"),
    ("暗杠", "B"),
    ("两杠子", "A"),

    # ("单骑胡牌", "B"),
    # ("立直棒*1", "D"),
    # ("立直棒*2", "C"),
    # ("立直棒*3", "B"),

    # ("听牌张数*1", "D"),
    # ("听牌张数*2", "D"),
    # ("听牌张数*3", "C"),
    # ("听牌张数*4", "B"),
    # ("听牌张数*5", "A"),
    # ("听牌张数*6", "A"),
    # ("听牌张数*7", "S"),
    # ("听牌张数*8", "S"),
    # ("听牌张数*9", "S+"),

]

def series_key(name: str) -> str:
    """
    提取规则名称的系列前缀。

    示例: "宝牌*1" -> "宝牌"，普通条目保持原样
    """
    return name.split("*", 1)[0].strip()


def pick_level_items(
    items: list[str], count: int, rng: random.Random
) -> list[str]:
    """
    从指定等级的规则列表中随机抽取指定数量的规则。

    同一等级内，同一系列最多抽一个。

    参数:
        items: 该等级的所有规则名称列表
        count: 需要抽取的规则数量
        rng: 随机数生成器实例

    返回:
        抽取到的规则名称列表

    异常:
        ValueError: 当可抽规则数量不足时抛出
    """
    shuffled: list[str] = items[:]
    rng.shuffle(shuffled)

    chosen: list[str] = []
    used_series: set[str] = set()

    for name in shuffled:
        key: str = series_key(name)
        if key in used_series:
            continue
        chosen.append(name)
        used_series.add(key)
        if len(chosen) == count:
            return chosen

    raise ValueError(
        f"该等级可抽数量不足：需要 {count} 个，实际最多只能抽 {len(chosen)} 个"
    )


def build_result() -> list[dict[str, str]]:
    """
    构建排名选择结果。

    根据 TARGET_COUNTS 配置，从各等级的 RULES 中随机抽取规则，
    确保同一系列的规则最多出现一次。

    返回:
        包含 25 个规则字典的列表，每个字典包含 "name" 键

    异常:
        ValueError: 当 TARGET_COUNTS 总和不为 25 或规则不足时抛出
    """
    rng: random.Random = random.Random(SEED)

    if sum(TARGET_COUNTS.values()) != 25:
        raise ValueError(
            f"TARGET_COUNTS 总和必须是 25，当前是 {sum(TARGET_COUNTS.values())}"
        )

    by_level: dict[str, list[str]] = defaultdict(list)
    for rule in RULES:
        by_level[rule[1]].append(rule[0])

    result: list[dict[str, str]] = []
    for level, count in TARGET_COUNTS.items():
        if count <= 0:
            continue
        pool: list[str] = by_level.get(level, [])
        if len(pool) < count:
            raise ValueError(
                f"{level} 级规则不足：需要 {count} 个，当前只有 {len(pool)} 个"
            )
        picked: list[str] = pick_level_items(pool, count, rng)
        result.extend({"name": f"{name} \n({level})"} for name in picked)

    rng.shuffle(result)

    return result


if __name__ == "__main__":
    result: list[dict[str, str]] = build_result()
    print(json.dumps(result, ensure_ascii=False))