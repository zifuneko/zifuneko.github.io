(function () {
  'use strict';

  function initArchiveFilter() {
    var root = document.getElementById('archive-filter');
    if (!root || root.dataset.afReady === '1') return;
    root.dataset.afReady = '1';

    var archive = document.getElementById('archive');
    if (!archive) return;

    var sortContainer = archive.querySelector('.article-sort');
    if (!sortContainer) return;

    var items = Array.prototype.slice.call(
      sortContainer.querySelectorAll('.article-sort-item:not(.year)')
    );
    var yearHeaders = Array.prototype.slice.call(
      sortContainer.querySelectorAll('.article-sort-item.year')
    );
    var countEl = root.querySelector('.af-count');
    var clearBtn = root.querySelector('.af-clear');
    var emptyEl = root.querySelector('.af-empty');
    var yearBtns = Array.prototype.slice.call(root.querySelectorAll('.af-chip[data-af-year]'));
    var tagBtns = Array.prototype.slice.call(root.querySelectorAll('.af-chip[data-af-tag]'));

    var selectedYears = new Set();
    var selectedTags = new Set();

    function parseHash() {
      var hash = (window.location.hash || '').replace(/^#/, '');
      if (!hash) return;
      var parts = hash.split('&');
      parts.forEach(function (part) {
        var idx = part.indexOf('=');
        if (idx === -1) return;
        var key = decodeURIComponent(part.slice(0, idx));
        var val = decodeURIComponent(part.slice(idx + 1));
        if (!val) return;
        if (key === 'year') {
          val.split(',').forEach(function (y) {
            if (y) selectedYears.add(y);
          });
        } else if (key === 'tag') {
          val.split(',').forEach(function (t) {
            if (t) selectedTags.add(t);
          });
        }
      });
    }

    function syncHash() {
      var params = [];
      if (selectedYears.size > 0) {
        params.push('year=' + Array.from(selectedYears).map(encodeURIComponent).join(','));
      }
      if (selectedTags.size > 0) {
        params.push('tag=' + Array.from(selectedTags).map(encodeURIComponent).join(','));
      }
      var nextHash = params.length ? '#' + params.join('&') : '';
      if (window.location.hash !== nextHash) {
        var base = window.location.pathname + window.location.search;
        if (window.history && window.history.replaceState) {
          window.history.replaceState(null, '', base + nextHash);
        }
      }
    }

    function applyFilter() {
      var visibleCount = 0;
      var visibleYears = new Set();

      items.forEach(function (el) {
        var y = el.getAttribute('data-year') || '';
        var tagsRaw = el.getAttribute('data-tags') || '[]';
        var tags = [];
        try {
          tags = JSON.parse(tagsRaw);
        } catch (e) {
          tags = [];
        }

        var matchYear = selectedYears.size === 0 || selectedYears.has(y);
        var matchTags = true;
        if (selectedTags.size > 0) {
          selectedTags.forEach(function (t) {
            if (tags.indexOf(t) === -1) matchTags = false;
          });
        }

        var show = matchYear && matchTags;
        el.classList.toggle('is-filtered-out', !show);
        if (show) {
          visibleCount++;
          if (y) visibleYears.add(y);
        }
      });

      yearHeaders.forEach(function (hdr) {
        var y = (hdr.textContent || '').trim();
        var showHdr = visibleYears.has(y);
        hdr.classList.toggle('is-filtered-out', !showHdr);
      });

      yearBtns.forEach(function (btn) {
        btn.classList.toggle('is-active', selectedYears.has(btn.getAttribute('data-af-year')));
      });
      tagBtns.forEach(function (btn) {
        btn.classList.toggle('is-active', selectedTags.has(btn.getAttribute('data-af-tag')));
      });

      var hasFilter = selectedYears.size > 0 || selectedTags.size > 0;
      if (countEl) {
        countEl.textContent = hasFilter
          ? '匹配 ' + visibleCount + ' / ' + items.length + ' 篇'
          : '共 ' + items.length + ' 篇';
      }
      if (clearBtn) {
        clearBtn.hidden = !hasFilter;
      }
      if (emptyEl) {
        emptyEl.hidden = visibleCount > 0;
      }

      syncHash();
    }

    yearBtns.forEach(function (btn) {
      btn.addEventListener('click', function () {
        var y = btn.getAttribute('data-af-year');
        if (selectedYears.has(y)) {
          selectedYears.delete(y);
        } else {
          selectedYears.add(y);
        }
        applyFilter();
      });
    });

    tagBtns.forEach(function (btn) {
      btn.addEventListener('click', function () {
        var t = btn.getAttribute('data-af-tag');
        if (selectedTags.has(t)) {
          selectedTags.delete(t);
        } else {
          selectedTags.add(t);
        }
        applyFilter();
      });
    });

    if (clearBtn) {
      clearBtn.addEventListener('click', function () {
        selectedYears.clear();
        selectedTags.clear();
        applyFilter();
      });
    }

    // 归档文章里的标签/年份假标签支持直接联动筛选
    sortContainer.addEventListener('click', function (ev) {
      var yearTag = ev.target.closest('.article-sort-tag.is-year[data-af-year]');
      if (yearTag) {
        ev.preventDefault();
        var y = yearTag.getAttribute('data-af-year');
        if (selectedYears.has(y)) {
          selectedYears.delete(y);
        } else {
          selectedYears.add(y);
        }
        applyFilter();
      }
    });

    parseHash();
    applyFilter();
  }

  if (document.readyState === 'loading') {
    document.addEventListener('DOMContentLoaded', initArchiveFilter);
  } else {
    initArchiveFilter();
  }
  document.addEventListener('pjax:complete', initArchiveFilter);
})();
