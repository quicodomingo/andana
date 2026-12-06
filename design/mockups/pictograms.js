/* andana weather pictograms, draft v1.
   Grid 48 x 48, one stroke weight (3 units), square ends, no fills except the surface colour
   used to hide what a cloud covers. Drawn in currentColor, so they take the text colour.
   Used at two sizes only: 40 px (rows) and 96 px (current weather).
   Usage: <span data-picto="rain" data-size="40"></span> */
(function () {
  var CLOUD = 'M14 36 H36 A8 8 0 0 0 35 20 A11 11 0 0 0 14 22 A7 7 0 0 0 14 36 Z';
  function cloud(dy, fill) {
    return '<path transform="translate(0 ' + (dy || 0) + ')" d="' + CLOUD + '" fill="' + (fill || 'none') + '"/>';
  }
  function rays(cx, cy, r1, r2, n) {
    var out = '';
    for (var i = 0; i < n; i++) {
      var a = i * 2 * Math.PI / n;
      out += '<line x1="' + (cx + r1 * Math.cos(a)).toFixed(1) + '" y1="' + (cy + r1 * Math.sin(a)).toFixed(1) +
             '" x2="' + (cx + r2 * Math.cos(a)).toFixed(1) + '" y2="' + (cy + r2 * Math.sin(a)).toFixed(1) + '"/>';
    }
    return out;
  }

  var P = {
    'clear':         '<circle cx="24" cy="24" r="8"/>' + rays(24, 24, 13, 19, 8),
    'clear-night':   '<path d="M28 8 A16 16 0 1 0 40 30 A12 12 0 0 1 28 8 Z"/>',
    'partly-cloudy': '<circle cx="17" cy="17" r="6"/>' + rays(17, 17, 10, 14, 8) + cloud(4, 'var(--surface, #1C1C1B)'),
    'cloudy':        cloud(0),
    'fog':           '<line x1="8" y1="16" x2="40" y2="16"/><line x1="12" y1="24" x2="36" y2="24"/><line x1="8" y1="32" x2="40" y2="32"/>',
    'drizzle':       cloud(-6) + '<line x1="19" y1="36" x2="18" y2="39"/><line x1="29" y1="36" x2="28" y2="39"/>',
    'rain':          cloud(-6) + '<line x1="17" y1="35" x2="14" y2="42"/><line x1="25" y1="35" x2="22" y2="42"/><line x1="33" y1="35" x2="30" y2="42"/>',
    'storm':         cloud(-6) + '<polyline points="27,33 21,40 27,40 21,47"/>',
    'snow':          cloud(-6) + '<line x1="16" y1="38" x2="16" y2="38"/><line x1="24" y1="38" x2="24" y2="38"/><line x1="32" y1="38" x2="32" y2="38"/><line x1="20" y1="45" x2="20" y2="45"/><line x1="28" y1="45" x2="28" y2="45"/>',
    'wind':          '<path d="M6 18 H30 A5 5 0 1 0 25 13"/><path d="M6 26 H38 A5 5 0 1 1 33 31"/><line x1="6" y1="34" x2="22" y2="34"/>'
  };

  function svg(name, size) {
    return '<svg width="' + size + '" height="' + size + '" viewBox="0 0 48 48" fill="none" stroke="currentColor" ' +
           'stroke-width="3" stroke-linecap="square" stroke-linejoin="miter" aria-hidden="true" style="display:block">' +
           (P[name] || '') + '</svg>';
  }

  window.Picto = { names: Object.keys(P), svg: svg };

  document.addEventListener('DOMContentLoaded', function () {
    document.querySelectorAll('[data-picto]').forEach(function (el) {
      el.innerHTML = svg(el.getAttribute('data-picto'), +(el.getAttribute('data-size') || 40));
    });
  });
})();
