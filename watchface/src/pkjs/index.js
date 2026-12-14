// PebbleKit JS entry point (runs on the phone).
var readyMessage = require('./ready').readyMessage;

Pebble.addEventListener('ready', function () {
  var info = null;
  try {
    info = Pebble.getActiveWatchInfo ? Pebble.getActiveWatchInfo() : null;
  } catch (e) {
    // Older phone apps have no watch info; log without the platform.
  }
  console.log(readyMessage(info));
});
