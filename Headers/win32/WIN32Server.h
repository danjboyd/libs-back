/* WIN32Server - Implements window handling for MSWindows

   Copyright (C) 2002,2005 Free Software Foundation, Inc.

   Written by: Fred Kiefer <FredKiefer@gmx.de>
   Date: March 2002
   Part of this code have been re-written by:
   Tom MacSween <macsweent@sympatico.ca>
   Date August 2005

   This file is part of the GNU Objective C User Interface Library.

   This library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Lesser General Public
   License as published by the Free Software Foundation; either
   version 2 of the License, or (at your option) any later version.

   This library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.	 See the GNU
   Lesser General Public License for more details.

   You should have received a copy of the GNU Lesser General Public
   License along with this library; see the file COPYING.LIB.
   If not, see <http://www.gnu.org/licenses/> or write to the 
   Free Software Foundation, 51 Franklin Street, Fifth Floor, 
   Boston, MA 02110-1301, USA.
*/

#ifndef _WIN32Server_h_INCLUDE
#define _WIN32Server_h_INCLUDE

#include <Foundation/NSNotification.h>
#include <Foundation/NSDebug.h>
#include <Foundation/NSString.h>
#include <Foundation/NSArray.h>
#include <Foundation/NSValue.h>
#include <Foundation/NSConnection.h>
#include <Foundation/NSRunLoop.h>
#include <Foundation/NSTimer.h>
#include <AppKit/AppKitExceptions.h>
#include <AppKit/NSApplication.h>
#include <AppKit/NSGraphics.h>
#include <AppKit/NSMenu.h>
#include <AppKit/NSWindow.h>
#include <AppKit/NSView.h>
#include <AppKit/NSEvent.h>
#include <AppKit/NSCursor.h>
#include <AppKit/NSText.h>
#include <AppKit/NSPopUpButton.h>
#include <AppKit/NSPanel.h>
#include <AppKit/DPSOperators.h>
#include <AppKit/NSImage.h>

#include <GNUstepGUI/GSDisplayServer.h>
#include <config.h>
#include <windows.h>

/* MINGW64 hack to build */
#ifdef __MINGW64__
#undef GWL_USERDATA
#define GWL_USERDATA GWLP_USERDATA 
#endif

/*
 This standard windows macros are missing in MinGW.  The definition
 here is almost correct, but will fail for multi monitor systems
*/
#ifndef GET_X_LPARAM
#define GET_X_LPARAM(p) ((int)(short)LOWORD(p))
#endif
#ifndef GET_Y_LPARAM
#define GET_Y_LPARAM(p) ((int)(short)HIWORD(p))
#endif

// The horizontal mousehweel message is missing in MinGW 
#ifndef WM_MOUSEHWHEEL
#define WM_MOUSEHWHEEL 0x020E
#endif

#define EVENT_WINDOW(lp) (GSWindowWithNumber((int)lp)) 

DWORD windowStyleForGSStyle(unsigned int style);

/* The kinds of caption region (-setCaptionRegionRects:kinds:count:forWindow:) */
typedef enum _GSCaptionRegionKind
{
  GSCaptionRegionDrag = 1,
  GSCaptionRegionMinimizeButton = 2,
  GSCaptionRegionZoomButton = 3,
  GSCaptionRegionCloseButton = 4
} GSCaptionRegionKind;
   
typedef struct w32serverFlags 
{
  BOOL HOLD_MINI_FOR_SIZE;        // override GS size event on miniturize
  BOOL _eventHandled;             // did we handle the event?
} serverFlags;

@interface WIN32Server : GSDisplayServer
{
  BOOL handlesWindowDecorations;
  BOOL usesNativeTaskbar;
  BOOL clientDrawsCaptions;
  BOOL perMonitorDPIAware;

  serverFlags flags;
  HINSTANCE hinstance;

  HWND currentFocus;
  HWND desiredFocus;
  HWND currentActive;
  HICON  currentAppIcon;
  NSMutableArray *monitorInfo;
}

- (BOOL) handlesWindowDecorations;
- (void) setHandlesWindowDecorations: (BOOL) b;

- (BOOL) usesNativeTaskbar;
- (void) setUsesNativeTaskbar: (BOOL) b;

/** Whether titled windows keep Windows' frame (borders, shadow, Snap and
 * the system menu) but leave the caption to the gui: the client area
 * reaches the window's top edge, and the window's decoration view draws
 * the title, the caption buttons and anything else in that row.  Only
 * used when the server handles window decorations.  Set it before any
 * window is created (the GSBackClientDrawsCaptions default, or a theme
 * as it loads).
 */
- (BOOL) clientDrawsCaptions;
- (void) setClientDrawsCaptions: (BOOL)flag;

/** Whether the process is per-monitor DPI aware (the GSBackDPIAware
 * default, or a theme's).  Windows then stops stretching the app's
 * windows on a scaled display; -resolutionForScreen: gives each monitor's
 * own scale, which the gui draws windows at (-[NSScreen
 * userSpaceScaleFactor]), and a window moved to a monitor with another
 * scale takes the size Windows suggests (WM_DPICHANGED).
 */
- (BOOL) isPerMonitorDPIAware;

/** The Windows monitor showing screen, or NULL. */
- (HMONITOR) monitorHandleForScreen: (int)screen;

/** Declares the parts of a window's caption row the gui drew, for a
 * window whose client draws its caption.  Each rect, in the window's base
 * coordinates, has a kind from GSCaptionRegionKind: the parts that drag
 * the window (and maximize it on a double click, and show the system menu
 * on a right click), and its minimize, zoom and close buttons, which Windows
 * also needs to know about (the zoom button shows Snap Layouts).  The
 * latest region containing a point wins; a point in none is the client's.
 * Clicks on the buttons reach the gui as ordinary mouse events.
 */
- (void) setCaptionRegionRects: (const NSRect *)rects
                         kinds: (const int *)kinds
                         count: (unsigned)count
                     forWindow: (int)win;

+ (void) initializeBackend;

- (LRESULT) windowEventProc: (HWND)hwnd : (UINT)uMsg 
		       : (WPARAM)wParam : (LPARAM)lParam;
			
- (void) setFlagsforEventLoop: (HWND)hwnd;

- (DWORD) windowStyleForGSStyle: (unsigned int) style;

- (void) resizeBackingStoreFor: (HWND)hwnd;

- (HDC) createHdcForScreen: (int)screen;
- (void) deleteScreenHdc: (HDC)hdc;

@end

@interface WIN32Server (w32_activate)

- (LRESULT) decodeWM_MOUSEACTIVATEParams: (WPARAM)wParam : (LPARAM)lParam 
						: (HWND)hwnd;
- (LRESULT) decodeWM_ACTIVEParams: (WPARAM)wParam : (LPARAM)lParam 
				 : (HWND)hwnd;
- (LRESULT) decodeWM_ACTIVEAPPParams: (HWND)hwnd : (WPARAM)wParam 
				    : (LPARAM)lParam;
- (void) decodeWM_NCACTIVATEParams: (WPARAM)wParam : (LPARAM)lParam 
				  : (HWND)hwnd;

@end

@interface WIN32Server (w32_movesize)

- (LRESULT) decodeWM_SIZEParams: (HWND)hwnd : (WPARAM)wParam : (LPARAM)lParam;
- (LRESULT) decodeWM_MOVEParams: (HWND)hwnd : (WPARAM)wParam : (LPARAM)lParam;
- (void) decodeWM_NCCALCSIZEParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (void) decodeWM_WINDOWPOSCHANGINGParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (void) decodeWM_WINDOWPOSCHANGEDParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (LRESULT) decodeWM_GETMINMAXINFOParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (LRESULT) decodeWM_ENTERSIZEMOVEParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (BOOL) decodeWM_TIMERParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (void) cancelSizeMoveForNestedEventLoop;
- (LRESULT) decodeWM_EXITSIZEMOVEParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (LRESULT) decodeWM_MOVINGParams: (HWND)hwnd : (WPARAM)wParam : (LPARAM)lParam;
- (LRESULT) decodeWM_SIZINGParams: (HWND)hwnd : (WPARAM)wParam : (LPARAM)lParam;

@end

@interface WIN32Server (w32_create)

- (LRESULT) decodeWM_NCCREATEParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (LRESULT) decodeWM_CREATEParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;

@end

@interface WIN32Server (w32_windowdisplay)

- (void) decodeWM_SHOWWINDOWParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (void) decodeWM_NCPAINTParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (LRESULT) decodeWM_ERASEBKGNDParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (void) decodeWM_PAINTParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (void) decodeWM_SYNCPAINTParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (void) decodeWM_CAPTURECHANGEDParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (HICON) decodeWM_GETICONParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (HICON) decodeWM_SETICONParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;

@end

@interface WIN32Server (w32_text_focus)

//- (LRESULT) decodeWM_SETTEXTParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (LRESULT) decodeWM_SETFOCUSParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (void) decodeWM_KILLFOCUSParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (void) decodeWM_GETTEXTParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;

@end

@interface WIN32Server (w32_General)

- (void) decodeWM_CLOSEParams: (WPARAM)wParam :(LPARAM)lParam :(HWND)hwnd;
- (void) decodeWM_DESTROYParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (void) decodeWM_NCDESTROYParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (void) decodeWM_QUERYOPENParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (void) decodeWM_SYSCOMMANDParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (void) decodeWM_COMMANDParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;
- (void) decodeWM_THEMECHANGEDParams: (WPARAM)wParam : (LPARAM)lParam : (HWND)hwnd;

@end

// FIXME: Keep all of the extra window data in one place

// Extra window data accessed via GetWindowLong

enum _WIN_EXTRA_BYTES
{
  OFF_LEVEL       = 0,
  OFF_ORDERED     = OFF_LEVEL + sizeof(DWORD),
  IME_INFO        = OFF_ORDERED + sizeof(DWORD),
  WIN_EXTRABYTES  = IME_INFO + sizeof(DWORD)
};


// Pointer to this struct set in IME_INFO extra bytes space for
// handling IME composition processing between various windows...
typedef struct IME_INFO_S
{
  DWORD   isOpened;
  BOOL    isComposing;
  
  LPVOID  readString;
  DWORD   readStringLength;
  LPVOID  compString;
  DWORD   compStringLength;
  
  DWORD   compositionMode;
  DWORD   sentenceMode;
} IME_INFO_T;


// Extra window data allocated using objc_malloc in WM_CREATE and accessed via
// the GWL_USERDATA pointer

typedef struct _win_intern {
  BOOL useHDC;
  BOOL backingStoreEmpty;
  HDC hdc; 
  HGDIOBJ old;
  MINMAXINFO minmax;
  NSBackingStoreType type;
#if (BUILD_GRAPHICS==GRAPHICS_cairo)
  void *surface;
#endif
  NSRect *captionRects;            // set by -setCaptionRegionRects:...
  int *captionKinds;
  unsigned captionRegionCount;
  BOOL hasShadowFrame;             // a borderless window given a shadow
} WIN_INTERN;

/* Create a drawable of the given size for a device context.

   The bitmap is a 32 bit DIB section rather than a device dependent bitmap so
   that the alpha byte of a pixel can be addressed; the winlib drawing paths
   maintain that byte, which is what gives a window an alpha channel. The rows
   run top down, so a row index is a device y coordinate. A device that will
   not make a DIB section gets a device dependent bitmap as before, and the
   alpha maintenance then finds no bits and does nothing. */
static inline HBITMAP
WIN32CreateDrawable(HDC hDC, int width, int height)
{
  BITMAPINFO info;
  void      *bits = NULL;
  HBITMAP    bitmap;

  if (width < 1)
    {
      width = 1;
    }
  if (height < 1)
    {
      height = 1;
    }

  ZeroMemory(&info, sizeof(info));
  info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  info.bmiHeader.biWidth = width;
  info.bmiHeader.biHeight = -height;
  info.bmiHeader.biPlanes = 1;
  info.bmiHeader.biBitCount = 32;
  info.bmiHeader.biCompression = BI_RGB;

  bitmap = CreateDIBSection(hDC, &info, DIB_RGB_COLORS, &bits, NULL, 0);
  if (bitmap == NULL)
    {
      return CreateCompatibleBitmap(hDC, width, height);
    }
  return bitmap;
}

#endif /* _WIN32Server_h_INCLUDE */
