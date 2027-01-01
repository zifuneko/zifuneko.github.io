(function () {
  'use strict';

  var WEEKDAY_LABELS = ['周日', '周一', '周二', '周三', '周四', '周五', '周六'];
  var MONTH_LABELS = ['1月', '2月', '3月', '4月', '5月', '6月', '7月', '8月', '9月', '10月', '11月', '12月'];
  var GAP = 3; // 与 CSS 的 --cc-gap 保持一致

  // 贡献权重：代码文件 1 分、源码提交 0.5 分、文章 3 分
  var WEIGHT = { code: 1, commit: 0.5, post: 3 };

  // 扩展名 → 语言名（代码清单里显示得更直观）
  var LANG_LABEL = {
    cpp: 'C++', cc: 'C++', cxx: 'C++', hpp: 'C++ 头文件', c: 'C', h: 'C 头文件',
    py: 'Python', mbt: 'MoonBit', mbti: 'MoonBit', java: 'Java', kt: 'Kotlin',
    cs: 'C#', go: 'Go', rs: 'Rust', rb: 'Ruby', php: 'PHP', swift: 'Swift',
    zig: 'Zig', lua: 'Lua', js: 'JavaScript', mjs: 'JavaScript', ts: 'TypeScript',
    tsx: 'TypeScript', vue: 'Vue', html: 'HTML', css: 'CSS', scss: 'SCSS',
    json: 'JSON', md: 'Markdown', ipynb: 'Jupyter', g4: 'ANTLR', sql: 'SQL',
    tex: 'LaTeX', s: '汇编', asm: '汇编', sh: 'Shell', bat: '批处理', ps1: 'PowerShell',
    yml: 'YAML', yaml: 'YAML', toml: 'TOML'
  };

  // 扩展名 → 颜色族（清单里的语言标签用不同淡色区分）
  var LANG_GROUP = {
    cpp: 'cpp', cc: 'cpp', cxx: 'cpp', hpp: 'cpp', c: 'c', h: 'c',
    py: 'py', sh: 'py', bat: 'py', ps1: 'py',
    mbt: 'mbt', mbti: 'mbt',
    js: 'web', mjs: 'web', ts: 'web', tsx: 'web', vue: 'web',
    html: 'web', css: 'web', scss: 'web', json: 'web',
    md: 'text', ipynb: 'text', tex: 'text', sql: 'data',
    yml: 'data', yaml: 'data', toml: 'data'
  };

  function langGroup(ext) {
    return LANG_GROUP[ext] || 'other';
  }

  function parseKey(key) {
    var parts = String(key).split('-');
    return new Date(Number(parts[0]), Number(parts[1]) - 1, Number(parts[2]));
  }

  function keyOf(date) {
    var m = date.getMonth() + 1;
    var d = date.getDate();
    return date.getFullYear() + '-' + (m < 10 ? '0' + m : m) + '-' + (d < 10 ? '0' + d : d);
  }

  function addDays(date, n) {
    var d = new Date(date.getTime());
    d.setDate(d.getDate() + n);
    return d;
  }

  // 某一天所在周的周日（与数据生成器的对齐方式一致）
  function sundayOf(date) {
    var d = new Date(date.getFullYear(), date.getMonth(), date.getDate());
    d.setDate(d.getDate() - d.getDay());
    return d;
  }

  // YYYY-MM-DD 可直接按字符串比较，判断是否落在 [start, end] 闭区间
  function inRange(key, startKey, endKey) {
    return key >= startKey && key <= endKey;
  }

  // 构建时间 → 「2026 年 12 月 27 日 11:05」，告诉读者这份数据是何时统计的
  function formatStamp(iso) {
    var d = new Date(iso);
    if (isNaN(d.getTime())) return '';
    var mm = d.getMinutes();
    var hh = d.getHours();
    return d.getFullYear() + ' 年 ' + (d.getMonth() + 1) + ' 月 ' + d.getDate() + ' 日 ' +
      (hh < 10 ? '0' + hh : hh) + ':' + (mm < 10 ? '0' + mm : mm);
  }

  // 一天里三块内容的加权贡献值
  function scoreOf(info, codeList) {
    var posts = info && info.posts ? info.posts.length : 0;
    var commits = info && info.commits ? info.commits.length : 0;
    var codes = codeList ? codeList.length : 0;
    return posts * WEIGHT.post + commits * WEIGHT.commit + codes * WEIGHT.code;
  }

  // 按加权分值分档：≤4 / ≤8 / ≤12 / >12
  function levelOf(score) {
    if (!score) return 0;
    if (score <= 4) return 1;
    if (score <= 8) return 2;
    if (score <= 12) return 3;
    return 4;
  }

  function resolveDataUrl() {
    var script = document.currentScript;
    if (!script) {
      var all = document.getElementsByTagName('script');
      for (var i = all.length - 1; i >= 0; i--) {
        if (all[i].src && all[i].src.indexOf('contrib-calendar.js') !== -1) { script = all[i]; break; }
      }
    }
    if (script && script.src) {
      return script.src.replace(/js\/contrib-calendar\.js(\?.*)?$/, 'contrib.json');
    }
    return '/contrib.json';
  }

  var root = document.getElementById('cc-calendar');
  if (!root) return;

  var weeksEl = document.getElementById('cc-weeks');
  var monthsEl = document.getElementById('cc-months');
  var summaryEl = document.getElementById('cc-summary');
  var detailEl = document.getElementById('cc-detail');
  var yearEl = document.getElementById('cc-year');
  var updatedEl = document.getElementById('cc-updated');
  var tip = document.createElement('div');
  tip.className = 'cc-tip';
  document.body.appendChild(tip);

  var days = {};
  var todayKey = '';
  var currentYearData = null;
  var codeDays = {};
  var codeTotals = { files: 0, lines: 0, days: 0 };
  var currentKey = '';

  // 记住当前看的是哪天：写进 #hash，从代码页返回或刷新后还能回到同一天
  function readHashKey() {
    var raw = String(location.hash || '').replace(/^#/, '');
    return /^\d{4}-\d{2}-\d{2}$/.test(raw) ? raw : '';
  }

  function writeHashKey(key) {
    if (!key) return;
    try {
      if (location.hash !== '#' + key) history.replaceState(null, '', '#' + key);
    } catch (err) {}
  }

  function cellOf(key) {
    if (!key) return null;
    return weeksEl.querySelector('.cc-cell[data-date="' + key + '"]');
  }

  function restoreActive() {
    var cell = cellOf(currentKey);
    if (cell) cell.classList.add('is-active');
  }

  function codeCountOf(key) {
    var list = codeDays[key];
    return list ? list.length : 0;
  }

  function buildGrid(yearData) {
    currentYearData = yearData;
    days = yearData.days || {};
    weeksEl.innerHTML = '';
    monthsEl.innerHTML = '';

    var start = parseKey(yearData.start);
    var end = parseKey(yearData.end);
    var cursor = new Date(start.getTime());
    var lastMonth = -1;
    var lastLabelWeek = -10;
    var weekIndex = 0;

    while (cursor <= end) {
      var column = document.createElement('div');
      column.className = 'cc-week';

      if (weekIndex === 0) {
        var label = document.createElement('span');
        label.className = 'cc-month-label';
        label.textContent = MONTH_LABELS[cursor.getMonth()];
        label.style.gridColumn = String(weekIndex + 1);
        monthsEl.appendChild(label);
        lastMonth = cursor.getMonth();
        lastLabelWeek = weekIndex;
      }

      for (var i = 0; i < 7; i++) {
        var cellDate = new Date(cursor.getTime());
        cellDate.setDate(cellDate.getDate() + i);
        var key = keyOf(cellDate);
        var cell = document.createElement('button');
        cell.type = 'button';
        cell.className = 'cc-cell';

        if (cellDate > end || cellDate < start) {
          cell.className += ' cc-cell-empty';
          cell.disabled = true;
          cell.tabIndex = -1;
        } else {
          var info = days[key];
          var codeList = codeDays[key];
          var score = scoreOf(info, codeList);
          cell.className += ' lv' + levelOf(score);
          cell.setAttribute('data-date', key);
          cell.setAttribute('data-count', String(score));
          if (score) cell.setAttribute('aria-label', key + '，贡献值 ' + score);
        }

        if (key === todayKey) cell.className += ' is-today';

        column.appendChild(cell);
      }

      weeksEl.appendChild(column);

      var nextWeekStart = new Date(cursor.getTime());
      nextWeekStart.setDate(nextWeekStart.getDate() + 7);
      if (nextWeekStart <= end) {
        var firstOfNext = new Date(nextWeekStart.getFullYear(), nextWeekStart.getMonth(), 1);
        if (nextWeekStart.getMonth() !== lastMonth && firstOfNext < nextWeekStart && weekIndex + 1 - lastLabelWeek >= 3) {
          var mLabel = document.createElement('span');
          mLabel.className = 'cc-month-label';
          mLabel.textContent = MONTH_LABELS[nextWeekStart.getMonth()];
          mLabel.style.gridColumn = String(weekIndex + 2);
          monthsEl.appendChild(mLabel);
          lastMonth = nextWeekStart.getMonth();
          lastLabelWeek = weekIndex + 1;
        }
      }

      cursor.setDate(cursor.getDate() + 7);
      weekIndex += 1;
    }

    monthsEl.style.gridTemplateColumns = 'repeat(' + weekIndex + ', var(--cc-cell))';
    fillWidth(weekIndex);

    var totals = yearData.totals || { activeDays: 0, posts: 0, commits: 0 };
    var rangeStart = yearData.start;
    var rangeEnd = yearData.end;
    var yearCodeFiles = 0;
    var yearScore = 0;
    var scoreKeys = {};
    Object.keys(codeDays).forEach(function (k) {
      if (!inRange(k, rangeStart, rangeEnd)) return;
      yearCodeFiles += codeDays[k].length;
      scoreKeys[k] = true;
    });
    Object.keys(days).forEach(function (k) { scoreKeys[k] = true; });
    Object.keys(scoreKeys).forEach(function (k) {
      if (!inRange(k, rangeStart, rangeEnd)) return;
      yearScore += scoreOf(days[k], codeDays[k]);
    });

    summaryEl.innerHTML = '';
    var strong = document.createElement('strong');
    strong.textContent = String(totals.activeDays + countCodeDays(yearData));
    summaryEl.appendChild(strong);
    summaryEl.appendChild(document.createTextNode(' 天有记录 · 文章 '));
    var p = document.createElement('strong');
    p.textContent = String(totals.posts);
    summaryEl.appendChild(p);
    summaryEl.appendChild(document.createTextNode(' 篇 · 代码 '));
    var f = document.createElement('strong');
    f.textContent = String(yearCodeFiles);
    summaryEl.appendChild(f);
    summaryEl.appendChild(document.createTextNode(' 个文件 · 提交 '));
    var c = document.createElement('strong');
    c.textContent = String(totals.commits);
    summaryEl.appendChild(c);
    summaryEl.appendChild(document.createTextNode(' 次 · 贡献值 '));
    var s = document.createElement('strong');
    s.textContent = yearScore.toLocaleString('en-US');
    summaryEl.appendChild(s);
  }

  // 只写代码、没发文章也没提交的日子也算「有记录」
  function countCodeDays(yearData) {
    var extra = 0;
    Object.keys(codeDays).forEach(function (k) {
      if (!inRange(k, yearData.start, yearData.end)) return;
      var info = yearData.days[k];
      if (!info || !info.count) extra += 1;
    });
    return extra;
  }

  // 让热力图铺满可用宽度：先算格子尺寸，再写回 CSS 变量
  function fillWidth(columns) {
    var scroll = root.querySelector('.cc-scroll');
    var weekday = root.querySelector('.cc-weekdays');
    if (!scroll || !columns) return;

    var avail = scroll.clientWidth - (weekday ? weekday.getBoundingClientRect().width + 8 : 34);
    var cell = (avail - (columns - 1) * GAP) / columns;
    if (!isFinite(cell) || cell > 18) cell = 18;
    cell = Math.floor(cell * 10) / 10;
    if (cell < 7) cell = 7;

    root.style.setProperty('--cc-cell', cell + 'px');

    var guard = 0;
    while (scroll.scrollWidth > scroll.clientWidth + 1 && cell > 7) {
      cell -= 0.5;
      root.style.setProperty('--cc-cell', cell + 'px');
      guard += 1;
      if (guard > 30) break;
    }
  }

  function renderDetail(key) {
    var info = days[key];
    var codeList = codeDays[key] || [];
    detailEl.innerHTML = '';

    var date = parseKey(key);
    var head = document.createElement('div');
    head.className = 'cc-detail-head';
    var title = document.createElement('span');
    title.className = 'cc-detail-date';
    title.textContent = key + ' · ' + WEEKDAY_LABELS[date.getDay()];
    head.appendChild(title);

    var score = scoreOf(info, codeList);
    var meta = document.createElement('span');
    meta.className = 'cc-detail-meta';
    meta.textContent = score ? '贡献值 ' + score : '这天还是空白';
    head.appendChild(meta);
    detailEl.appendChild(head);

    if (!info && !codeList.length) {
      var empty = document.createElement('p');
      empty.className = 'cc-detail-empty';
      empty.textContent = '没有文章，也没有提交和代码。空白也是一天。';
      detailEl.appendChild(empty);
      return;
    }

    if (info && info.posts && info.posts.length) {
      var sec = document.createElement('div');
      sec.className = 'cc-section';
      var h = document.createElement('span');
      h.className = 'cc-section-title';
      h.textContent = '文章 ' + info.posts.length + ' 篇 · ' + (info.posts.length * WEIGHT.post) + ' 分';
      sec.appendChild(h);

      var ul = document.createElement('ul');
      ul.className = 'cc-post-list';
      info.posts.forEach(function (post) {
        var li = document.createElement('li');
        var a = document.createElement('a');
        a.href = post.url;
        a.textContent = post.title;
        li.appendChild(a);
        if (post.excerpt) {
          var em = document.createElement('em');
          em.textContent = post.excerpt;
          li.appendChild(em);
        }
        ul.appendChild(li);
      });
      sec.appendChild(ul);
      detailEl.appendChild(sec);
    }

    if (codeList.length) {
      var codeSec = document.createElement('div');
      codeSec.className = 'cc-section';
      var codeTitle = document.createElement('span');
      codeTitle.className = 'cc-section-title';
      var codeLines = 0;
      codeList.forEach(function (item) { codeLines += (item.lines || 0); });
      codeTitle.textContent = '代码 ' + codeList.length + ' 个文件 · ' + codeLines + ' 行 · ' + (codeList.length * WEIGHT.code) + ' 分';
      codeSec.appendChild(codeTitle);

      var codeUl = document.createElement('ul');
      codeUl.className = 'cc-code-list';
      codeList.forEach(function (item) {
        var li = document.createElement('li');
        var a = document.createElement('a');
        a.className = 'cc-code-row';
        a.href = item.url;
        a.title = item.name + (item.lines ? '（' + item.lines + ' 行）' : '');

        var nameEl = document.createElement('span');
        nameEl.className = 'cc-code-name';
        nameEl.textContent = item.name;
        a.appendChild(nameEl);

        var metaEl = document.createElement('span');
        metaEl.className = 'cc-code-meta';

        var badge = document.createElement('span');
        badge.className = 'cc-code-lang cc-lang-' + (item.group || langGroup(item.lang));
        badge.textContent = item.label || LANG_LABEL[item.lang] || item.lang;
        metaEl.appendChild(badge);

        var facts = [];
        if (item.lines) facts.push(item.lines + ' 行');
        if (item.size) facts.push(item.size < 1024 ? item.size + ' B' : (item.size / 1024).toFixed(1) + ' KB');
        var factEl = document.createElement('span');
        factEl.className = 'cc-code-facts';
        factEl.textContent = facts.join(' · ');
        metaEl.appendChild(factEl);

        a.appendChild(metaEl);
        li.appendChild(a);
        codeUl.appendChild(li);
      });
      codeSec.appendChild(codeUl);
      detailEl.appendChild(codeSec);
    }

    if (info && info.commits && info.commits.length) {
      var cSec = document.createElement('div');
      cSec.className = 'cc-section';
      var ch = document.createElement('span');
      ch.className = 'cc-section-title';
      ch.textContent = '源码提交 ' + info.commits.length + ' 次 · ' + (info.commits.length * WEIGHT.commit) + ' 分';
      cSec.appendChild(ch);

      var cl = document.createElement('ul');
      cl.className = 'cc-commit-list';
      info.commits.forEach(function (commit) {
        var li = document.createElement('li');
        var code = document.createElement('code');
        code.textContent = commit.hash;
        li.appendChild(code);
        var msg = document.createElement('span');
        msg.className = 'cc-commit-msg';
        msg.textContent = commit.msg;
        li.appendChild(msg);
        if (commit.files && commit.files.length) {
          var files = document.createElement('span');
          files.className = 'cc-commit-files';
          var short = commit.files.map(function (f) { return f.split('/').pop(); });
          var shown = short.slice(0, 3);
          var total = Math.max(commit.fileCount || 0, short.length);
          var rest = total - shown.length;
          files.textContent = shown.join(' · ') + (rest > 0 ? ' 等 ' + total + ' 个文件' : '');
          files.title = commit.files.slice(0, 12).join('\n') + (total > 12 ? '\n…' : '');
          li.appendChild(files);
        }
        cl.appendChild(li);
      });
      cSec.appendChild(cl);
      detailEl.appendChild(cSec);
    }
  }

  function select(key, cell) {
    var actives = weeksEl.querySelectorAll('.cc-cell.is-active');
    for (var i = 0; i < actives.length; i++) actives[i].classList.remove('is-active');
    if (cell) cell.classList.add('is-active');
    currentKey = key || '';
    renderDetail(key);
    writeHashKey(currentKey);
  }

  weeksEl.addEventListener('click', function (event) {
    var cell = event.target.closest('.cc-cell');
    if (!cell || !cell.getAttribute('data-date') || cell.disabled) return;
    select(cell.getAttribute('data-date'), cell);
  });

  weeksEl.addEventListener('mouseover', function (event) {
    var cell = event.target.closest('.cc-cell');
    if (!cell || !cell.getAttribute('data-date')) return;
    var count = Number(cell.getAttribute('data-count') || 0);
    var date = cell.getAttribute('data-date');
    var parsed = parseKey(date);
    tip.textContent = date + ' ' + WEEKDAY_LABELS[parsed.getDay()] + ' · ' + (count ? '贡献值 ' + count : '无记录');
    var rect = cell.getBoundingClientRect();
    tip.style.left = rect.left + rect.width / 2 + 'px';
    tip.style.top = rect.top - 8 + 'px';
    tip.classList.add('is-visible');
  });

  weeksEl.addEventListener('mouseout', function (event) {
    var cell = event.target.closest('.cc-cell');
    if (cell) tip.classList.remove('is-visible');
  });

  window.addEventListener('scroll', function () {
    tip.classList.remove('is-visible');
  }, { passive: true });

  var resizeTimer = null;
  window.addEventListener('resize', function () {
    if (resizeTimer) clearTimeout(resizeTimer);
    resizeTimer = setTimeout(function () {
      if (currentYearData) {
        buildGrid(currentYearData);
        restoreActive();
      }
    }, 180);
  });

  if (yearEl) {
    yearEl.addEventListener('change', function () {
      var target = findView(yearEl.value);
      if (!target) return;
      buildGrid(target);
      var todayCell = weeksEl.querySelector('.cc-cell[data-date="' + todayKey + '"]');
      if (todayCell) {
        select(todayKey, todayCell);
      } else {
        var last = weeksEl.querySelectorAll('.cc-cell[data-date]');
        if (last.length) select(last[last.length - 1].getAttribute('data-date'), last[last.length - 1]);
        else renderDetail(target.start);
      }
    });
  }

  var allYears = [];
  var views = [];

  // 把刚开头、只有寥寥几天的当前年合并成「最近一年」滚动窗口（约 53 周），
  // 下拉里只保留它和已经走完的完整自然年，避免年初一大片空白。
  function buildViews(years, today) {
    var list = [];
    var endDate = parseKey(today);
    var startDate = addDays(sundayOf(endDate), -52 * 7);
    var startKey = keyOf(startDate);
    var endKey = today;

    var merged = {};
    var posts = 0;
    var commits = 0;
    var activeDays = 0;

    years.forEach(function (y) {
      Object.keys(y.days || {}).forEach(function (k) {
        if (!inRange(k, startKey, endKey) || merged[k]) return;
        var entry = y.days[k];
        merged[k] = entry;
        posts += (entry.posts || []).length;
        commits += (entry.commits || []).length;
        if ((entry.posts || []).length + (entry.commits || []).length > 0) activeDays += 1;
      });
    });

    list.push({
      key: 'recent',
      label: '最近',
      year: 'recent',
      start: startKey,
      end: endKey,
      days: merged,
      totals: { activeDays: activeDays, posts: posts, commits: commits }
    });

    var currentYear = Number(today.slice(0, 4));
    var byYear = {};
    years.forEach(function (y) { byYear[String(y.year)] = y; });

    // 代码归档可能早于博客文章和 git 初始化（例如 2024 年的源码），
    // 这些只存在于 code-index 的年份也要补进下拉，否则跨年滚动后就选不到了。
    Object.keys(codeDays).forEach(function (k) {
      var y = k.slice(0, 4);
      if (!byYear[y]) byYear[y] = null; // 占位：该年没有文章/提交，只有代码
    });

    Object.keys(byYear).sort().reverse().forEach(function (yearStr) {
      var y = byYear[yearStr];
      if (y) {
        // 还没走完的当前自然年已被「最近」覆盖，不再单独占一个选项
        if (Number(y.year) === currentYear && y.end === today) return;
        list.push({
          key: yearStr,
          label: yearStr + ' 年',
          year: y.year,
          start: y.start,
          end: y.end,
          days: y.days || {},
          totals: y.totals || { activeDays: 0, posts: 0, commits: 0 }
        });
      } else {
        var yearNum = Number(yearStr);
        var jan1 = new Date(yearNum, 0, 1);
        list.push({
          key: yearStr,
          label: yearStr + ' 年',
          year: yearNum,
          start: keyOf(sundayOf(jan1)),
          end: yearStr + '-12-31',
          days: {},
          totals: { activeDays: 0, posts: 0, commits: 0 }
        });
      }
    });

    return list;
  }

  function findView(key) {
    for (var i = 0; i < views.length; i++) {
      if (views[i].key === String(key)) return views[i];
    }
    return null;
  }

  // 某个日期该落在哪个视图：先找对应的完整自然年，找不到（如刚开头的当前年）就用「最近一年」
  function viewForKey(dateKey) {
    var year = Number(dateKey.slice(0, 4));
    for (var i = 0; i < views.length; i++) {
      var v = views[i];
      if (v.key !== 'recent' && Number(v.year) === year && inRange(dateKey, v.start, v.end)) {
        return v;
      }
    }
    var recent = findView('recent');
    if (recent && inRange(dateKey, recent.start, recent.end)) return recent;
    return views[0] || null;
  }

  // 同页内改 hash（比如粘贴 /calendar/#2024-11-03）也要切到那一天，不用整页重载
  window.addEventListener('hashchange', function () {
    var key = readHashKey();
    if (!key || !views.length) return;
    var target = viewForKey(key);
    if (!target) return;
    if (!currentYearData || currentYearData.key !== target.key) {
      if (yearEl) yearEl.value = target.key;
      buildGrid(target);
    }
    var cell = cellOf(key);
    if (!cell) {
      buildGrid(target);
      cell = cellOf(key);
    }
    if (cell) select(key, cell);
  });

  function loadJson(url) {
    return fetch(url, { cache: 'no-store' }).then(function (res) {
      return res.ok ? res.json() : null;
    }).catch(function () { return null; });
  }

  function codeIndexUrl() {
    var base = resolveDataUrl();
    return base.replace(/contrib\.json(\?.*)?$/, 'code-index.json');
  }

  Promise.all([loadJson(resolveDataUrl()), loadJson(codeIndexUrl())])
    .then(function (results) {
      var payload = results[0];
      var codePayload = results[1];
      if (!payload) throw new Error('empty');

      if (codePayload) {
        codeDays = codePayload.days || {};
        codeTotals = codePayload.totals || codeTotals;
      }

      allYears = (payload.years || []).filter(function (y) { return y && y.year; });
      todayKey = payload.today || keyOf(new Date());
      if (!allYears.length) throw new Error('empty');

      if (updatedEl && payload.generatedAt) {
        var stamp = formatStamp(payload.generatedAt);
        if (stamp) updatedEl.textContent = '数据更新于 ' + stamp;
      }

      views = buildViews(allYears, todayKey);

      if (yearEl) {
        yearEl.innerHTML = '';
        views.forEach(function (item) {
          var opt = document.createElement('option');
          opt.value = item.key;
          opt.textContent = item.label;
          yearEl.appendChild(opt);
        });
      }

      var wantedKey = readHashKey();
      var initial = (wantedKey && viewForKey(wantedKey)) || views[0];
      if (yearEl) yearEl.value = initial.key;

      buildGrid(initial);

      // 优先回到 hash 里记的那天，其次今天，再退到本年最后一个可点格子
      var targetCell = cellOf(wantedKey) || cellOf(todayKey);
      var targetKey = targetCell ? targetCell.getAttribute('data-date') : '';
      if (!targetCell) {
        var last = weeksEl.querySelectorAll('.cc-cell[data-date]');
        if (last.length) {
          targetCell = last[last.length - 1];
          targetKey = targetCell.getAttribute('data-date');
        }
      }
      if (targetCell) select(targetKey, targetCell);
    })
    .catch(function () {
      summaryEl.textContent = '数据加载失败';
      detailEl.innerHTML = '<p class="cc-detail-empty">没有读到 contrib.json，可能是本地还没生成过站点。</p>';
    });
})();
