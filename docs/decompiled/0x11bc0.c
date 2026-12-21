// sub_11BC0 @ 0x11bc0 size 0x13
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__thiscall sub_11BC0(int this)
{
  _DWORD *result; // eax

  if ( --*(_WORD *)(this + 28) == 0 )
    return ULI::`scalar deleting destructor'((_DWORD *)this, 1);
  return result;
}

