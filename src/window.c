// A window with a label and a button. CMakeLists.txt selects this program.
// This file is valid C and C++.
#include <stdio.h>
#include <xila/graphics.h>

static int32_t show(XilaGraphicsObjectHandle label, unsigned presses) {
  char text[32];
  snprintf(text, sizeof(text), "Button presses: %u", presses);
  return xila_graphics_label_set_text(label, text);
}

int main(void) {
  // The name and the icon of the running application. shortcuts/main.json holds
  // the same values for the launcher. The color is blue, green, red.
  const XilaGraphicsColor color = {88, 107, 53};
  XilaGraphicsObjectHandle window, label, button, caption;
  if (xila_graphics_window_create(&window) != 0 ||
      xila_graphics_window_set_icon(window, "C", color) != 0 ||
      xila_graphics_window_set_caption(window, "Xila C App", 0) != 0 ||
      xila_graphics_object_set_flex_flow(window,
                                         XILA_GRAPHICS_FLEX_FLOW_COLUMN) != 0 ||
      xila_graphics_label_create(window, &label) != 0 || show(label, 0) != 0 ||
      xila_graphics_button_create(window, &button) != 0 ||
      xila_graphics_label_create(button, &caption) != 0 ||
      xila_graphics_label_set_text(caption, "Press me") != 0) {
    return 1;
  }

  unsigned presses = 0;
  for (;;) {
    XilaGraphicsEventRecord event;
    uint32_t size;
    // The application sleeps here until the window has an event.
    if (xila_graphics_window_wait_event(window, UINT32_MAX) != 0 ||
        xila_graphics_window_pop_event(window, XilaGraphicsEVENT_RECORD_VERSION,
                                       (uint8_t *)&event, sizeof(event),
                                       &size) != 0) {
      return 1;
    }
    if (event.kind == XilaGraphicsEVENT_CLOSE_REQUESTED) {
      return 0;
    }
    if (event.kind == XILA_GRAPHICS_EVENT_CODE_CLICKED &&
        event.target == button && show(label, ++presses) != 0) {
      return 1;
    }
  }
}
