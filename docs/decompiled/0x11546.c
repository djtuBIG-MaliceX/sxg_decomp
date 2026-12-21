// sub_11546 @ 0x11546 size 0x2a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __thiscall sub_11546(_DWORD *this)
{
  void *v2; // ecx
  void (__stdcall *v3)(_DWORD *, _DWORD); // eax

  v2 = (void *)*(this + 9);
  if ( v2 != nullptr )
  {
    v3 = (void (__stdcall *)(_DWORD *, _DWORD))*(this + 3);
    if ( v3 != nullptr )
      v3(this, *(this + 4));
    else
      ExFreePool(v2);
    *(this + 9) = 0;
  }
  *(this + 5) = 0;
}

