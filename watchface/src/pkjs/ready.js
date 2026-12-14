// The log line the phone side writes when PebbleKit JS is ready.
// Kept apart from index.js so Node tests can load it without the Pebble runtime.

/**
 * @param {{platform?: string}|null|undefined} watchInfo Pebble.getActiveWatchInfo(), when available.
 * @returns {string}
 */
function readyMessage(watchInfo) {
  if (watchInfo && watchInfo.platform) {
    return 'Steck ready on ' + watchInfo.platform;
  }
  return 'Steck ready';
}

module.exports = { readyMessage: readyMessage };
