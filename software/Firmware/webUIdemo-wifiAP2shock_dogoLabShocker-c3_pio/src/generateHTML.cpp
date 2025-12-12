#include "generateHTML.h"
#include "main.h"

// ------------------ 生成 HTML 的函数 ------------------

String generateHTML() {
  String html =
    "<!DOCTYPE html><html><head>"
    "<meta charset='UTF-8'>"
    "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
    "<title>SHOCK⚡8266 控制面板</title>"
    "<style>"
    "body {"
    "  margin: 0;"
    "  padding: 16px;"
    "  font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', system-ui, sans-serif;"
    "  background: #020617;"          /* 深色背景 */
    "  color: #e5e7eb;"
    "}"
    ".container {"
    "  max-width: 520px;"            /* 比原来更大一点 */
    "  margin: 0 auto;"
    "}"
    "h1 {"
    "  font-size: 24px;"
    "  margin: 0 0 8px 0;"
    "}"
    ".subtitle {"
    "  font-size: 14px;"
    "  color: #9ca3af;"
    "  margin-bottom: 16px;"
    "}"
    ".card {"
    "  background: rgba(15,23,42,0.96);"
    "  border-radius: 18px;"
    "  padding: 16px 18px;"
    "  box-shadow: 0 18px 45px rgba(0,0,0,0.45);"
    "  border: 1px solid rgba(148,163,184,0.25);"
    "}"
    ".control-group {"
    "  margin-bottom: 18px;"
    "}"
    ".control-header {"
    "  display: flex;"
    "  justify-content: space-between;"
    "  align-items: center;"
    "  font-size: 15px;"
    "  margin-bottom: 6px;"
    "}"
    ".control-label {"
    "  font-weight: 500;"
    "}"
    ".control-value {"
    "  font-family: 'SF Mono', ui-monospace, Menlo, Monaco, Consolas, 'Liberation Mono', 'Courier New', monospace;"
    "  font-size: 14px;"
    "  color: #a5b4fc;"
    "}"
    "input[type=range] {"
    "  -webkit-appearance: none;"
    "  width: 100%;"
    "  height: 8px;"                 /* 滑条更粗一点 */
    "  border-radius: 999px;"
    "  background: #1f2937;"
    "  outline: none;"
    "}"
    "input[type=range]::-webkit-slider-thumb {"
    "  -webkit-appearance: none;"
    "  width: 18px;"                 /* 拇指变大，触控更方便 */
    "  height: 18px;"
    "  border-radius: 50%;"
    "  background: #38bdf8;"
    "  box-shadow: 0 0 0 4px rgba(56,189,248,0.25);"
    "  cursor: pointer;"
    "}"
    "input[type=range]::-moz-range-thumb {"
    "  width: 18px;"
    "  height: 18px;"
    "  border-radius: 50%;"
    "  background: #38bdf8;"
    "  box-shadow: 0 0 0 4px rgba(56,189,248,0.25);"
    "  cursor: pointer;"
    "}"
    ".section-title {"
    "  font-size: 14px;"
    "  font-weight: 500;"
    "  margin: 18px 0 8px 0;"
    "  color: #9ca3af;"
    "  text-transform: uppercase;"
    "  letter-spacing: 0.08em;"
    "}"
    ".row {"
    "  display: flex;"
    "  align-items: center;"
    "  justify-content: space-between;"
    "  gap: 12px;"
    "  margin-top: 8px;"
    "}"
    ".row-left {"
    "  display: flex;"
    "  align-items: center;"
    "  gap: 8px;"
    "  font-size: 15px;"
    "}"
    "#switch {"
    "  transform: scale(1.4);"       /* 开关放大 */
    "}"
    "select {"
    "  padding: 6px 10px;"
    "  border-radius: 999px;"
    "  border: 1px solid #4b5563;"
    "  background: #020617;"
    "  color: #e5e7eb;"
    "  font-size: 14px;"
    "}"
    "</style>"
    "</head><body>"
    "<div class='container'>"
    "<h1>控制面板</h1>"
    "<p class='subtitle'>原始参数调节 · 请谨慎升档，注意安全</p>"
    "<div class='card'>"

    "<div class='section-title'>PARAMETERS</div>";

  // 滑条 1: 感觉级数
  html +=
    "<div class='control-group'>"
    "  <div class='control-header'>"
    "    <span class='control-label'>感觉强度 (0–100%)</span>"
    "    <span class='control-value' id='value1'>" + String(slider_temp[0]) + "</span>"
    "  </div>"
    "  <input type='range' min='0' max='100' step='1'"
    "         value='" + String(slider_temp[0]) + "'"
    "         onchange='updateSlider(1, this.value)' />"
    "</div>";

  // 滑条 2: 触发脚脉宽
  html +=
    "<div class='control-group'>"
    "  <div class='control-header'>"
    "    <span class='control-label'>触发脚 脉宽 (μs)</span>"
    "    <span class='control-value' id='value2'>" + String(slider_temp[1]) + "</span>"
    "  </div>"
    "  <input type='range' min='0' max='200' step='1'"
    "         value='" + String(slider_temp[1]) + "'"
    "         onchange='updateSlider(2, this.value)' />"
    "</div>";

  // 滑条 3: 触发脚周期
  html +=
    "<div class='control-group'>"
    "  <div class='control-header'>"
    "    <span class='control-label'>触发脚 周期 (ms)</span>"
    "    <span class='control-value' id='value3'>" + String(slider_temp[2]) + "</span>"
    "  </div>"
    "  <input type='range' min='0' max='30' step='1'"
    "         value='" + String(slider_temp[2]) + "'"
    "         onchange='updateSlider(3, this.value)' />"
    "</div>";

  // 滑条 4: 触发/感觉 次数
  html +=
    "<div class='control-group'>"
    "  <div class='control-header'>"
    "    <span class='control-label'>触发脚 触发感觉 个数</span>"
    "    <span class='control-value' id='value4'>" + String(slider_temp[3]) + "</span>"
    "  </div>"
    "  <input type='range' min='1' max='100' step='1'"
    "         value='" + String(slider_temp[3]) + "'"
    "         onchange='updateSlider(4, this.value)' />"
    "</div>";

  // 滑条 5: 触发每次感觉周期
  html +=
    "<div class='control-group'>"
    "  <div class='control-header'>"
    "    <span class='control-label'>触发每次感觉 周期 (ms)</span>"
    "    <span class='control-value' id='value5'>" + String(slider_temp[4]) + "</span>"
    "  </div>"
    "  <input type='range' min='0' max='1000' step='1'"
    "         value='" + String(slider_temp[4]) + "'"
    "         onchange='updateSlider(5, this.value)' />"
    "</div>";

  // 开关 + 模式选择 分成一行
  String checkedStr = (switch_temp == 1) ? "checked" : "";
  html +=
    "<div class='section-title'>SAFETY & MODE</div>"
    "<div class='row'>"
    "  <div class='row-left'>"
    "    <input type='checkbox' id='switch' onchange='updateSwitch(this.checked)' " + checkedStr + " />"
    "    <span>⚠️总开关 注意使用安全</span>"
    "  </div>"
    "  <div>"
    "    <label for='mode' style='font-size:13px;color:#9ca3af;margin-right:4px;'>模式</label>"
    "    <select id='mode' onchange='updateMode(this.value)'>";

  struct ModeOption { String value; String label; };
  ModeOption modes[] = {
    {"0", "AC 反向"},
    {"1", "AC 正向"},
    {"2", "AC 双向"},
    {"3", "DC 直流"}
  };
  for (auto mode : modes) {
    html += "<option value='" + mode.value + "'" +
            (mode.value.equals(selectedMode_temp) ? " selected" : "") +
            ">" + mode.label + "</option>";
  }

  html +=
    "    </select>"
    "  </div>"
    "</div>"   // .row
    "</div>"   // .card
    "</div>"   // .container
    "<script>"
    "function updateSlider(sliderId, value) {"
    "  document.getElementById('value' + sliderId).innerText = value;"
    "  fetch(`/slider`, {"
    "    method: 'POST',"
    "    headers: { 'Content-Type': 'application/x-www-form-urlencoded' },"
    "    body: `slider=${sliderId}&value=${value}`"
    "  }).then(response => {"
    "    if (!response.ok) throw new Error('Network response was not ok.');"
    "  }).catch(error => console.error('Fetch error:', error));"
    "}"
    "function updateSwitch(state) {"
    "  fetch(`/switch`, {"
    "    method: 'POST',"
    "    headers: { 'Content-Type': 'application/x-www-form-urlencoded' },"
    "    body: `state=${state}`"
    "  }).then(response => {"
    "    if (!response.ok) throw new Error('Network response was not ok.');"
    "  }).catch(error => console.error('Fetch error:', error));"
    "}"
    "function updateMode(mode) {"
    "  fetch(`/mode`, {"
    "    method: 'POST',"
    "    headers: { 'Content-Type': 'application/x-www-form-urlencoded' },"
    "    body: `mode=${mode}`"
    "  }).then(response => {"
    "    if (!response.ok) throw new Error('Network response was not ok.');"
    "  }).catch(error => console.error('Fetch error:', error));"
    "}"
    "</script>"
    "</body></html>";

  return html;
}




// // ------------------ 生成 HTML 的函数 ------------------ 旧的，备份



// String generateHTML() {
//   String html = "<html><head><meta charset='UTF-8'><title>SHOCK⚡8266 控制面板</title></head><body>"
//                 "<h1>原始参数调节</h1>"
//                 "<script>"
//                 "function updateSlider(sliderId, value) {"
//                 " document.getElementById('value' + sliderId).innerText = value;"
//                 " fetch(`/slider`, {"
//                 "   method: 'POST',"
//                 "   headers: { 'Content-Type': 'application/x-www-form-urlencoded' },"
//                 "   body: `slider=${sliderId}&value=${value}`"
//                 " }).then(response => {"
//                 "   if (!response.ok) throw new Error('Network response was not ok.');"
//                 " }).catch(error => console.error('Fetch error:', error));"
//                 "}"
//                 "function updateSwitch(state) {"
//                 " fetch(`/switch`, {"
//                 "   method: 'POST',"
//                 "   headers: { 'Content-Type': 'application/x-www-form-urlencoded' },"
//                 "   body: `state=${state}`"
//                 " }).then(response => {"
//                 "   if (!response.ok) throw new Error('Network response was not ok.');"
//                 " }).catch(error => console.error('Fetch error:', error));"
//                 "}"
//                 "function updateMode(mode) {"
//                 " fetch(`/mode`, {"
//                 "   method: 'POST',"
//                 "   headers: { 'Content-Type': 'application/x-www-form-urlencoded' },"
//                 "   body: `mode=${mode}`"
//                 " }).then(response => {"
//                 "   if (!response.ok) throw new Error('Network response was not ok.');"
//                 " }).catch(error => console.error('Fetch error:', error));"
//                 "}"
//                 "</script>";

//   // 滑条 1: 感觉级数
//   html += "<div>感觉 级数 0~15: <input type='range' min='0' max='150' step='1' value='" + String(slider_temp[0]) + "' onchange='updateSlider(1, this.value)' />"
//           "<span id='value1'>" + String(slider_temp[0]) + "</span></div>";

//   // 滑条 2: 触发脚脉宽
//   html += "<div>触发脚 脉宽 us: <input type='range' min='0' max='150' step='1' value='" + String(slider_temp[1]) + "' onchange='updateSlider(2, this.value)' />"
//           "<span id='value2'>" + String(slider_temp[1]) + "</span></div>";

//   // 滑条 3: 触发脚周期
//   html += "<div>触发脚 周期 ms: <input type='range' min='0' max='30' step='1' value='" + String(slider_temp[2]) + "' onchange='updateSlider(3, this.value)' />"
//           "<span id='value3'>" + String(slider_temp[2]) + "</span></div>";

//   // 滑条 4: 触发/感觉 次数
//   html += "<div>触发脚 触发/感觉 个: <input type='range' min='0' max='100' step='1' value='" + String(slider_temp[3]) + "' onchange='updateSlider(4, this.value)' />"
//           "<span id='value4'>" + String(slider_temp[3]) + "</span></div>";

//   // 滑条 5: 触发每次感觉周期
//   html += "<div>触发每次感觉 周期 ms: <input type='range' min='0' max='1000' step='1' value='" + String(slider_temp[4]) + "' onchange='updateSlider(5, this.value)' />"
//           "<span id='value5'>" + String(slider_temp[4]) + "</span></div>";

//   // 开关对应 checkbox
//   String checkedStr = (switch_temp == 1) ? "checked" : "";
//   html += "<div><input type='checkbox' id='switch' onchange='updateSwitch(this.checked)' " + checkedStr + " /> 安全磁🥰贴哦</div>";

//   // 下拉框
//   html += "<div>模式选择: <select id='mode' onchange='updateMode(this.value)'>";
//   String modes[] = {"Option 0", "Option 1", "Option 2", "Option 3"};
//   for (String mode : modes) {
//       html += "<option value='" + mode + "'" + (mode.equals(selectedMode_temp) ? " selected" : "") + ">" + mode + "</option>";
//   }
//   html += "</select></div>";

//   html += "</body></html>";

//   return html;
// }
