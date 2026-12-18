// SPDX-License-Identifier: Apache-2.0
"use strict";
const assert = require("node:assert/strict");
const bt_rule = require("../../site/site.js");
const {rules} = require("../../data/site/fit.json");
const {order, cases} = require("../fixtures/fit.json");

for (const row of cases) {
    const answers = Object.fromEntries(order.map((key, i) => [key, row[i]]));
    assert.equal(bt_rule(rules, answers).id, answers.want, row.join(", "));
}
console.log(`${cases.length} Check yours cases passed`);
