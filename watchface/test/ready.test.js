// The phone side's ready log line (src/pkjs/ready.js).
import { createRequire } from 'node:module';
import assert from 'node:assert/strict';
import { test } from 'node:test';

const require = createRequire(import.meta.url);
const { readyMessage } = require('../src/pkjs/ready.js');

test('names the watch platform when the phone knows it', () => {
  assert.equal(readyMessage({ platform: 'gabbro' }), 'Steck ready on gabbro');
});

test('falls back to a plain line without watch info', () => {
  assert.equal(readyMessage(null), 'Steck ready');
  assert.equal(readyMessage(undefined), 'Steck ready');
  assert.equal(readyMessage({}), 'Steck ready');
});
