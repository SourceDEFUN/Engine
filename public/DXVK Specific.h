// Credits: https://github.com/Opvolger/source-engine/blob/2ad46537610c83a418737505c02337217ea21067/public/togl/dxvk_d3d9.h
// TODO: Possibly false copyright ownership @ the original file?

#ifndef WIYOGVNWBVEOYNHBVG
#define WIYOGVNWBVEOYNHBVG

#ifndef DXVK
#error "DXVK Specific header is only for DXVK builds!"
#endif

#include "tier0/platform.h"
#include "tier0/basetypes.h"

// Engine macros that break the C++ headers DXVK includes (<cstring>, ...)
#pragma push_macro("strncpy")
#pragma push_macro("_snprintf")
#undef strncpy
#undef _snprintf

// The engine's POSIX typedefs differ from DXVK's for these two: ULONG is unsigned long
// (8 bytes) in the engine but a 32-bit integer in Windows/DXVK (COM AddRef/Release return
// it), HMODULE is an integer in the engine. Give DXVK's versions another name.
// #define ULONG   DXVK_ULONG
// #define HMODULE DXVK_HMODULE

#include <windows.h>
#include <d3d9.h>

// Only the D3DX math (+ shader) declarations: the full d3dx9.h pulls in GDI/COM types
// that DXVK's native headers do not have. The D3DX functions the engine uses are
// implemented in materialsystem/shaderapidx9/dxvk_d3dx9.cpp (there is no d3dx9 library).
#define __D3DX9_H__
#include <limits.h>
#include <float.h>
#define D3DX_DEFAULT         ((UINT)-1)
#define D3DX_DEFAULT_NONPOW2 ((UINT)-2)
#define D3DX_DEFAULT_FLOAT   FLT_MAX
#include <d3dx9math.h>

// class D3DXMATRIX : public D3DMATRIX
// {
// public:
// 	D3DXMATRIX operator*( const D3DXMATRIX &o ) const;
// 	operator float* ();
// 	float& operator()( int row, int column );
// 	const float& operator()( int row, int column ) const;
// 	bool operator != ( const D3DXMATRIX& src ) const;
// };

// ID3DXBuffer (from d3dx9core.h, which needs GDI types), needed by d3dx9shader.h
typedef struct ID3DXBuffer *LPD3DXBUFFER;
#undef INTERFACE
#define INTERFACE ID3DXBuffer
DECLARE_INTERFACE_(ID3DXBuffer, IUnknown)
{
	STDMETHOD(QueryInterface)(THIS_ REFIID riid, void **out) PURE;
	STDMETHOD_(ULONG, AddRef)(THIS) PURE;
	STDMETHOD_(ULONG, Release)(THIS) PURE;
	STDMETHOD_(void *, GetBufferPointer)(THIS) PURE;
	STDMETHOD_(DWORD, GetBufferSize)(THIS) PURE;
};
#undef INTERFACE
#include <d3dx9shader.h>

#undef ULONG
#undef HMODULE

// DXVK's windows_base.h defines ZeroMemory as a macro; the engine declares its own
// ZeroMemory() function on Linux (tier0/mem.h).
#undef ZeroMemory
#undef RtlZeroMemory

#pragma pop_macro("_snprintf")
#pragma pop_macro("strncpy")

#endif

// ImageLoader::D3DFormatToImageFormat & co. need D3DFORMAT: declared in imageformat.h only
// when this header was included (see there). Handles "imageformat.h first" order.
#include "bitmap/imageformat.h"
namespace ImageLoader
{
	ImageFormat D3DFormatToImageFormat( D3DFORMAT format );
	D3DFORMAT ImageFormatToD3DFormat( ImageFormat format );
}