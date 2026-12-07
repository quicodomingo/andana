/* andana widget mockups: language, navigation indicator, toolbar.
   URL options: ?lang=ca|es|en  &nav=scale|dots|none  &embed (no toolbar, used by index.html)
   A page defines, before loading this file:
     window.STRINGS = { ca: {key: text}, es: {...}, en: {...} }   texts for [data-t="key"]
     window.PAGE = { index: 0, count: 5, nav: true }               position in the widget list */
(function () {
  var params = new URLSearchParams(location.search);
  var LANGS = ['ca', 'es', 'en'];
  var NAVS = ['scale', 'dots', 'none'];
  var lang = LANGS.indexOf(params.get('lang')) >= 0 ? params.get('lang') : 'ca';
  var nav = NAVS.indexOf(params.get('nav')) >= 0 ? params.get('nav') : 'dots';
  var embed = params.has('embed');

  function applyStrings(root) {
    var s = window.STRINGS && window.STRINGS[lang];
    if (!s) return;
    (root || document).querySelectorAll('[data-t]').forEach(function (el) {
      var k = el.getAttribute('data-t');
      if (s[k] != null) el.textContent = s[k];
    });
    document.documentElement.lang = lang;
  }

  /* Draws the indicator into `el`. Returns {set(index, animate)}. */
  function renderNav(el, mode, count, index) {
    el.innerHTML = '';
    el.className = 'nav nav-' + mode;
    if (mode === 'scale') {
      var stops = [];
      for (var i = 0; i < count; i++) stops.push(count > 1 ? Math.round(i * 40 / (count - 1)) : 0);
      var mids = [];
      for (var j = 0; j < stops.length - 1; j++) {
        var m = (stops[j] + stops[j + 1]) / 2;
        if (m === Math.floor(m)) mids.push(m);
      }
      for (var t = 0; t <= 40; t++) {
        var d = document.createElement('div');
        d.className = 'tick ' + (stops.indexOf(t) >= 0 ? 'long' : mids.indexOf(t) >= 0 ? 'mid' : 'short');
        d.style.left = (112 + t * 20) + 'px';
        el.appendChild(d);
      }
      var needle = document.createElement('div');
      needle.className = 'needle';
      el.appendChild(needle);
      var api = {
        set: function (i, animate) {
          needle.style.transition = animate ? 'left 320ms cubic-bezier(0.2, 0, 0, 1)' : 'none';
          needle.style.left = (112 + stops[i] * 20 - 1) + 'px';
        }
      };
      api.set(index, false);
      return api;
    }
    if (mode === 'dots') {
      var wrap = document.createElement('div');
      wrap.className = 'dots';
      var dots = [];
      for (var k = 0; k < count; k++) {
        var dot = document.createElement('div');
        dot.className = 'dot';
        wrap.appendChild(dot);
        dots.push(dot);
      }
      el.appendChild(wrap);
      var dapi = {
        set: function (i) { dots.forEach(function (x, n) { x.classList.toggle('on', n === i); }); }
      };
      dapi.set(index);
      return dapi;
    }
    return { set: function () {} };
  }

  function link(text, key, value, current) {
    var p = new URLSearchParams(location.search);
    p.set(key, value);
    return '<a href="?' + p.toString() + '"' + (value === current ? ' class="on"' : '') + '>' + text + '</a>';
  }

  function toolbar() {
    var bar = document.createElement('div');
    bar.className = 'toolbar';
    var back = new URLSearchParams({ lang: lang, nav: nav });
    bar.innerHTML =
      '<a href="index.html?' + back.toString() + '">All mockups</a>' +
      '<div class="group"><span>Language</span>' +
      link('ca', 'lang', 'ca', lang) + link('es', 'lang', 'es', lang) + link('en', 'lang', 'en', lang) + '</div>' +
      '<div class="group"><span>Indicator</span>' +
      link('scale', 'nav', 'scale', nav) + link('dots', 'nav', 'dots', nav) + link('none', 'nav', 'none', nav) + '</div>';
    document.body.appendChild(bar);
  }

  window.Andana = { lang: lang, nav: nav, embed: embed, renderNav: renderNav, applyStrings: applyStrings };

  document.addEventListener('DOMContentLoaded', function () {
    if (embed) document.body.classList.add('embed');
    applyStrings();
    var page = window.PAGE;
    var screen = document.querySelector('.screen');
    if (page && screen && page.nav !== false) {
      var el = document.createElement('div');
      screen.appendChild(el);
      renderNav(el, nav, page.count, page.index);
    }
    if (!embed && page) toolbar();
    if (!params.has("noink")) alignInk();
  });

  /* Optical alignment: shift each big number left by its first glyph's side bearing,
     so its visible edge sits on the margin like the text above and below it.
     ("1" at 160 px has about 17 px of empty space on its left.) The firmware does the same
     with the glyph offset from the font data. */
  function alignInk() {
    var ctx = document.createElement('canvas').getContext('2d');
    document.fonts.load('500 160px "Hanken Grotesk"').then(function () {
      document.querySelectorAll('.t-l').forEach(function (el) {
        var first = el.textContent.trim().charAt(0);
        if (!first) return;
        ctx.font = '500 160px "Hanken Grotesk"';
        var bearing = -ctx.measureText(first).actualBoundingBoxLeft; // positive = empty space on the left
        el.style.marginLeft = (-bearing).toFixed(1) + 'px';
      });
    });
  }
})();
