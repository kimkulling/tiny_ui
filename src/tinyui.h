/*
MIT License

Copyright (c) 2022-2026 Kim Kulling

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
#pragma once

/**
 * @file tinyui.h
 * @brief Main header file for the TinyUI library.
 *
 * This file contains the core types, structures, and interfaces for the TinyUI library,
 * including widget definitions, context management, and rendering interfaces.
 */

#include "tinyui_config.h"

#include <cstdint>
#include <cassert>
#include <vector>
#include <list>
#include <string>
#include <unordered_map>

#include "stb_image.h"

/*
 ==============================================================================
 * Documentation                                                              *
 *
 * Introduction
 * The intention of this UI-Library is to help people (special me) to develop
 * ingame UI's more easily. You can introduce the code to create the widgets and
 * dialogs directly in you c/c++ code.
 *
 * Supported widgets
 * Todo
 ==============================================================================
 *  Changelog:
 *  ==========
 *  0.0.5: New features:
 *         - Unittests 
 *  0.0.4: Bugfixes:
 *         - Fixed version number in changelog.
 *  0.0.3: New features:
 *         - Added treeview widget.
 *         - Added checkbox widget.
 *         - Added support for keyboard input.
 *  0.0.2: New features:
 *         - Added mouse hover event support.
 *         - Added progress bar widget.
 *  0.0.1: Initial version.
 ==============================================================================
 */

// Compiler configurations ----------------------------------------------------
#if defined(_MSC_VER) && !defined(_CRT_SECURE_NO_WARNINGS)
#   define _CRT_SECURE_NO_WARNINGS
#endif

#if defined(_WIN32) || defined(_WIN64)
#   define TINYUI_WINDOWS
#   ifndef WIN32_LEAN_AND_MEAN
#       define WIN32_LEAN_AND_MEAN // Minimal windows header
#   endif // WIN32_LEAN_AND_MEAN
#elif defined(__gnu_linux__)
#   define TINYUI_GNU_LINUX
#elif defined(__APPLE__) || defined(__MACH__)
#   error "Currently not supported platform"
#elif defined(__ANDROID__)
#   define TINYUIE_ANDROID
#endif

#ifdef TINYUI_WINDOWS
#   include <windows.h>
#   include <Commdlg.h>
#endif

#define tui_new(x) new x
#define tui_new_array(x, size) new x[size]
#define tui_delete(x) delete x
#define tui_delete_array(x) delete[] x

// Forward declarations -------------------------------------------------------

namespace tinyui {

struct SurfaceImpl;
struct FontImpl;
struct Widget;

struct SDLContext;

// Type declarations ----------------------------------------------------------

/// @brief The unique identifier type used for widgets.
using Id = uint64_t;

/// @brief The return code type used in the ui library.
using ret_code = int32_t;

/// @brief The widget handle struct.
struct WidgetHandle {
    static constexpr Id RootItem = 0;       ///< The root item id.
    static constexpr Id InvalidId = 999999; ///< The invalid id of the widget handle.
    Id mId{InvalidId};                      ///< The unique id of the widget.

    /// @brief Check if the widget handle is valid.
    /// @return true if the widget handle is valid, false if not.
    bool isValid() const {
        return mId != InvalidId;
    }

    /// @brief Will return the root item;
    /// @return Thhe root item.
    static WidgetHandle getRootHandle() {
        static WidgetHandle root;
        root.mId = RootItem;
        return root;
    }
};

/// @brief The operation was cancelled.
static constexpr ret_code OpCancelled = -5;
/// @brief The context is invalid.
static constexpr ret_code InvalidContext = -4;
/// @brief The invalid render handle return code.
static constexpr ret_code InvalidRenderHandle = -3;
/// @brief The invalid handle return code.
static constexpr ret_code InvalidHandle = -2;
/// @brief The general error code. This will indicate an error, which was not related to a special operation.
static constexpr ret_code ErrorCode = -1;
/// @brief The ok code, everything was fine.
static constexpr ret_code ResultOk  = 0;

/// @brief The version struct, used to describe the version of the tiny ui library.
struct Version {
    uint32_t major{0};   ///< The major version number.
    uint32_t minor{0};   ///< The minor version number.
    uint32_t patch{5};   ///< The patch version number.

    /// @brief The default class constructor.
    Version() = default;
};

/// @brief The default color type with 4 components.
struct Color4 {
    uint8_t r{ 1 };                         ///< The red component.
    uint8_t g{ 1 };                         ///< The green component.
    uint8_t b{ 1 };                         ///< The blue component.
    uint8_t a{ 1 };                         ///< The alpha component.
};

/// @brief The image data.
struct Image {
    SurfaceImpl *mSurfaceImpl{ nullptr };   ///< The surface implementation.
    int32_t mX{ 0 };                        ///< The width of the image.
    int32_t mY{ 0 };                        ///< The height of the image.
    int32_t mComp{ 0 };                     ///< The number of components.
};

/// @brief The image cache.
using ImageCache = std::unordered_map<std::string, Image*>;

/// @brief  A 2-dimensional vector
/// @tparam T The pod template type
template<class T>
struct Vec2 {
    T x{ -1 };     ///< The x-component
    T y{ -1 };     ///< The y-component

    /// @brief The default class constructor.
    Vec2() = default;

    /// @brief The constructor with the components.
    /// @param[in] x_    The x-component
    /// @param[in] y_    The y-component
    Vec2(T x_, T y_) : x(x_), y(y_) {}

    /// @brief The class destructor.
    ~Vec2() = default;
};

/// @brief 2D vector for signed 32-bit integer.
using Vec2i = Vec2<int32_t>;

/// @brief The point in 2D.
/// @tparam T The pod template type
template<class T>
struct Point2 {
    T x{ 0 };           ///< The x-coordinate.
    T y{ 0 };           ///< The y-coordinate.

    /// @brief The default class constructor.
    Point2() = default;

    /// @brief The class constructor
    /// @param x_ The x-coordinate.
    /// @param y_ The y-coordinate.
    Point2(T x_, T y_) : x(x_), y(y_) {}

    /// @brief The class destructor.
    ~Point2() = default ;

    /// @brief Set the point.
    /// @param x_ The x-coordinate.
    /// @param y_ The y-coordinate.
    void set(T x_, T y_) {
        x = x_;
        y = y_;
    }
};

/// @brief The point in 2D with integer values.
using Point2i = Point2<int32_t>;

/// @brief The rectangle in 2D.
struct Rect {
    Vec2i   top;        ///< The upper left corner.
    int32_t width{-1};  ///< The width of the rectangle.
    int32_t height{-1}; ///< The height of the rectangle.
    Vec2i   bottom;     ///< The lower right corner.

    /// @brief The default class constructor
    Rect() = default;

    /// @brief The class constructor
    /// @param x    The x-coordinate of the upper left corner.
    /// @param y    The y-coordinate of the upper left corner.
    /// @param w    The width of the rectangle.
    /// @param h    The height of the rectangle.
    Rect(int32_t x, int32_t y, int32_t w, int32_t h) {
        set(x, y, w, h);
    }

    /// @brief The class destructor.
    ~Rect() = default;

    /// @brief Check if a point is inside the rectangle.
    /// @param pt   The point to check.
    /// @return true if the point is inside the rectangle, false if not.
    bool isIn(const Point2i &pt) const {
        return isIn(pt.x, pt.y);
    }

    /// @brief Check if a point is inside the rectangle.
    /// @param x_   The x-coordinate of the point.
    /// @param y_   The y-coordinate of the point.
    /// @return true if the point is inside the rectangle, false if not.
    bool isIn(int x_, int y_) const {
        if (x_ >= top.x && y_ >= top.y && x_ <= bottom.x && y_ <= bottom.y) {
            return true;
        }
        return false;
    }

    /// @brief Set the rectangle.
    /// @param x    The x-coordinate of the upper left corner.
    /// @param y    The y-coordinate of the upper left corner.
    /// @param w    The width of the rectangle.
    /// @param h    The height of the rectangle.
    void set(int32_t x, int32_t y, int32_t w, int32_t h) {
        top.x = x;
        top.y = y;
        width = w;
        height = h;
        bottom.x = x + w;
        bottom.y = y + h;
    }

    /// @brief Merge the rectangle with another rectangle.
    /// @param r The rectangle to merge with.
    void mergeWithRect(const Rect &r) {
        int x1_ = top.x;
        if (x1_ > r.top.x || x1_ == -1) {
            x1_ = r.top.x;
        }
        int y1_ = top.y;
        if (y1_ > r.top.y || y1_ == -1) {
            y1_ = r.top.y;
        }

        int x2_ = bottom.x;
        if (x2_ < r.bottom.x || x2_ == -1) {
            x2_ = r.bottom.x;
        }
        int y2_ = bottom.y;
        if (y2_ < r.bottom.y || y2_ == -1) {
            y2_ = r.bottom.y;
        }
        set(x1_, y1_, x2_ - x1_, y2_ - y1_);
    }

    /// @brief Check if the rectangle is initialized.
    /// @return true if the rectangle is initialized, false if not.
    bool isInited() const {
        return top.x != -1 && top.y != -1 && width != -1 && height != -1;
    }
};

/// @brief The alignment enum.
enum class Alignment : int32_t {
    Invalid = -1,               ///< The invalid alignment.
    Left = 0,                   ///< The left alignment.
    Center,                     ///< The center alignment.
    Right,                      ///< The right alignment.
    Count                       ///< The number of alignments.
};

/// @brief The font description struct.
struct Font {
    const char *mName{nullptr}; ///< The name of the font.
    uint32_t mSize{12};         ///< The size of the font.
    FontImpl *mFont{nullptr};   ///< The font implementation.
};

/// @brief The font cache.
using FontCache = std::unordered_map<const char*, Font*>;

/// @brief The style struct.
///
/// The style struct is used to describe the style of the tiny ui.
struct Style {
    Color4  mClearColor;        ///< The clear color.
    Color4  mFg;                ///< The foreground color.
    Color4  mBg;                ///< The background color.
    Color4  mTextColor;         ///< The text color.
    Color4  mBorder;            ///< The border color.
    int32_t mMargin{8};         ///< The margin.
    Font    mFont;              ///< The font.
};

/// @brief The mouse state, used to describe different mouse events.
enum class MouseState {
    Invalid = -1,               ///< The invalid state
    LeftButton = 0,             ///< The left button
    MiddleButton,               ///< The middle button
    RightButton,                ///< The right button
    Count                       ///< The number of mouse states
};

/// @brief The log severity.
enum class LogSeverity {
    Invalid = -1,   ///< Marks an invalid entry
    Message = 0,    ///< A message
    Trace,          ///< A trace message
    Debug,          ///< A debug message
    Info,           ///< An info message
    Warn,           ///< A warning message
    Error,          ///< An error message
    Count           ///< The number of log severities
};

/// @brief The tiny ui events.
struct Events {
    static constexpr int32_t InvalidEvent = -1;             ///< The invalid event.
    static constexpr int32_t QuitEvent = 0;                 ///< The quit event.
    static constexpr int32_t MouseButtonDownEvent = 1;      ///< The mouse button down event.
    static constexpr int32_t MouseButtonUpEvent = 2;        ///< The mouse button up event.
    static constexpr int32_t MouseMoveEvent = 3;            ///< The mouse move event.
    static constexpr int32_t MouseHoverEvent = 4;           ///< The mouse hover event.
    static constexpr int32_t KeyDownEvent = 5;              ///< The key down event.
    static constexpr int32_t KeyUpEvent = 6;                ///< The key up event.
    static constexpr int32_t UpdateEvent = 7;               ///< The update event.
    static constexpr int32_t NumEvents = UpdateEvent + 1;   ///< The number of events.
};

/// @brief The payload identifier for the events.
enum class EventDataType : int32_t {
    Invalid = -1,   ///< The invalid event data type.
    FillState,      ///< The fill state.
    KeyDownState,   ///< The key down state.
    KeyUpState,     ///< The key up state.
    Count           ///< The number of event data
};

/// @brief The event data struct.
struct EventPayload {
    static constexpr size_t EventDataSize = 16;     ///< The size of the event data.
    EventDataType type{ EventDataType::Invalid };   ///< The event data type.
    uint8_t payload[EventDataSize] = {};            ///< The event data payload.
};

/// @brief This interface is used to store all neede message handlers.
struct CallbackI {
    /// The function callback
    typedef int (*funcCallback) (WidgetHandle id, void *data);
    /// The function callback array, not handled callbacks are marked as a nullptr.
    funcCallback mfuncCallback[Events::NumEvents];
    /// The data instance.
    void *mInstance{nullptr};
    /// The reference count for the callback interface, used for memory management.
    uint32_t mNumRefs{ 0 };

    /// @brief The default class constructor.
    CallbackI() : mfuncCallback{ nullptr } {
        clear();
        incRef();
    }

    /// @brief The class constructor
    /// @param callbackFunc The callback function.
    /// @param instance The instance to use.
    /// @param eventType The event type to use.
     CallbackI(funcCallback callbackFunc, void *instance, size_t eventType = Events::MouseButtonDownEvent) :
            mfuncCallback{ nullptr }, mInstance(instance) {
        clear();
        mfuncCallback[eventType] = callbackFunc;
    }

    /// @brief The class destructor.
    ~CallbackI() = default;

    /// @brief Will clear all callback functions.
    void clear() {
        for (size_t i = 0; i < Events::NumEvents; ++i) {
            mfuncCallback[i] = nullptr;
        }
    }

    /// @brief Increment the reference count.
    void incRef() {
        ++mNumRefs;
    }

    /// @brief Decrement the reference count.
    void decRef() {
        if (mNumRefs > 0) {
            --mNumRefs;
            if (mNumRefs <= 0) {
                delete this;
            }
        }
    }

    /// @brief Get the reference count.
    /// @return The reference count.
    uint32_t getRefs() const {
        return mNumRefs;
    }
};

/// @brief The event callback array.
using EventCallbackArray = std::vector<CallbackI*>;

/// @brief The event dispatch map.
using EventDispatchMap = std::unordered_map<int32_t, EventCallbackArray>;

/// @brief Function pointer declaration for callbacks.
typedef void (*tui_log_func) (LogSeverity severity, const char *message);

/// @brief The update callback list.
using UpdateCallbackList = std::list<CallbackI*>;

/// @brief The backend context, used to store the backend specific data.
struct BackendContext {
    void *mHandle{nullptr}; ///< The backend specific handle.
};

/// @brief The main context struct for the TinyUI library.
///
/// This struct holds all the global state and configuration for a TinyUI instance,
/// including the widget tree, styles, fonts, images, and event handling.
struct Context {
    bool               mCreated{false};             ///< The created state.
    bool               mRequestShutdown{false};     ///< The request shutdown state.
    Version            mVersion;                    ///< The version of the tiny ui library.
    const char        *mAppTitle{nullptr};          ///< The application title.
    const char        *mWindowsTitle{nullptr};      ///< The window title.
    BackendContext    *mBackendCtx{nullptr};        ///< The backend context.
    Style              mStyle{};                    ///< The active style.
    Widget            *mRoot{nullptr};              ///< The root widget.
    Widget            *mFocus{nullptr};             ///< The widget which is in focus.
    Font              *mDefaultFont{ nullptr };     ///< The default font.
    Font              *mSelectedFont{ nullptr };    ///< The selected font.
    Widget            *mCurrentParent{ nullptr };   ///< The current parent widget for new widgets.
    tui_log_func       mLogger{};                   ///< The logger function.
    EventDispatchMap   mEventDispatchMap;           ///< The event dispatch map.
    FontCache          mFontCache{};                ///< The font cache.
    ImageCache         mImageCache{};               ///< The image cache.
    UpdateCallbackList mUpdateCallbackList{};       ///< The update callback list.

    /// @brief Will create a new tiny ui context.
    /// @param title The title of the context.
    /// @param style The style to use.
    /// @return The created context.
    static Context *create(const char *title, const Style &style);
    
    /// @brief Will create a new tiny ui context.
    /// @param title The title of the context.
    /// @param style The style to use.
    /// @param logger The logger function to use.
    /// @return The created context.
    static Context *create(const char *title, const Style &style, tui_log_func logger);

    /// @brief Will destroy a valid tiny-ui context.
    /// @param ctx  The context to destroy.
    static void destroy(Context *ctx);

    /// @brief Will return the current tiny ui context.
    /// @return The current tiny ui context, nullptr if not created.
    static Context *getCurrent();

    /// @brief Will add an image to the image cache.
    /// @param name The name of the image.
    /// @param image The image to add.
    void addImage(const char *name, Image *image);

    /// @brief Will look for an image described by its name.
    /// @param name The name of the image.
    /// @return The image if found, nullptr otherwise.
    Image *getImage(const char *name);

    /// @brief Will add an image to the image cache.
    /// @param name The name of the image.
    /// @return true if successful.
    bool removeImage(const char *name);

    /// @brief Will load an image into the image cache.
    /// @param[in] filename  The name of the image to load.
    /// @return A pointer showing to the image or nullptr in case of an error.
    Image *loadIntoImageCache(const char *filename);

    void clearImageCache();

private:
    /// @brief The default class constructor
    Context() = default;

    /// @brief The class destructor.
    ~Context();
};

/// @brief The tiny ui application interface.
///
/// The tiny ui interface is used to create and manage the tiny ui context and to run the tiny ui.
struct TinyUi {
    /// @brief Will create the tinyui context.
    /// @param[in] title    The app title.
    /// @param[in] style    The style to use.
    /// @return true if successful.
    static bool createContext(const char *title, const Style &style);
    
    /// @brief Will create the tinyui context with a custom logger.
    /// @param[in] title    The app title.
    /// @param[in] style    The style to use.
    /// @param[in] logger   The custom logger function.
    /// @return true if successful.
    static bool createContext(const char *title, const Style &style, tui_log_func logger);
    
    /// @brief Will destroy the context.
    /// @return true if successful.
    static bool destroyContext();

    /// @brief Will return the current tiny ui context.
    /// @return The current tiny ui context.
    static Context &getContext();

    /// @brief Initialize the screen.
    /// @param[in] x The x-coordinate of the screen.
    /// @param[in] y The y-coordinate of the screen.
    /// @param[in] w The width of the screen.
    /// @param[in] h The height of the screen.
    /// @return ResultOk if the initialization was successful, ErrorCode if not.
    static ret_code initScreen(int32_t x, int32_t y, int32_t w, int32_t h);

    /// @brief Get the surface information.
    /// @param[out] w The width of the surface.
    /// @param[out] h The height of the surface.
    /// @return ResultOk if the information was retrieved, ErrorCode if not.
    static ret_code getSurfaceInfo(int32_t &w, int32_t &h);

    /// @brief Will return the center of the root surface.
    /// @param[in] x    The x-component of the surface center.
    /// @param[in] y    The x-component of the surface center.
    /// @return ResultOk if the information was retrieved, ErrorCode if not.
    static ret_code getSurfaceCenter(int32_t &x, int32_t &y);

    /// @brief Run the tiny ui.
    /// @return true if the tiny ui is running, false if not.
    static bool run();

    /// @brief Begins the rendering.
    /// @param[in] bg The background color for clearing.
    /// @return ResultOk if the rendering was started, ErrorCode if not.
    static ret_code beginRender(Color4 bg);

    /// @brief Ends the rendering.
    static ret_code endRender();

    /// @brief Render the ui.
    static void render();

    /// @brief Release the tiny ui context.
    /// @return ResultOk if the context was released, ErrorCode if not.
    static ret_code release();

    /// @brief Get the default style.
    /// @return The default style.
    static const Style &getDefaultStyle();

    /// @brief Set the default style.
    /// @param[in] style The style to set as default.
    static void setDefaultStyle(const Style &style);

    /// @brief Get the default font.
    /// @param[in] defaultFont The default font to set.
    static void setDefaultFont(const char *defaultFont);

    /// @brief Will return the current counted ticks in ms.
    /// @return The ticks in ms.
    static uint32_t getTicks();
};

// Utilities ------------------------------------------------------------------

/// @brief  Function to clamp the value in the given limits.
/// @param[in]  min      The lower bound for the value.
/// @param[in]  max      The upper bound for the value.
/// @param[out] value    The value to clamp.
template<class T>
inline void clamp(T min, T max, T &value) {
    if (value < min) {
        value = min;
    }
    if (value > max) {
        value = max;
    }
}

#ifdef TINYUI_TRACE_ENABLED
#  define TINYUI_TRACE(...) tinyui::TinyUi::getContext().mLogger(tinyui::LogSeverity::Trace, __VA_ARGS__)
#else
#  define TINYUI_TRACE(...)   
#endif // TINYUI_TRACE_ENABLED

} // Namespace TinyUi
