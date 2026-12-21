// sub_185C9 @ 0x185c9 size 0x134
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int sub_185C9()
{
  int result; // eax

  _EAX = 0;
  __asm { cpuid }
  dword_C559C = _EBX;
  dword_C55A0 = _EDX;
  dword_C55A4 = _ECX;
  _EAX = 1;
  __asm { cpuid }
  dword_C55A8 = (_EAX >> 8) & 0xF;
  dword_C55B0 = _EAX & 0xF;
  dword_C55B4 = _EDX & (_EDX >> 23);
  dword_C55AC = (unsigned __int8)_EAX >> 4;
  _EAX = 2;
  __asm { cpuid }
  dword_C55B8 = (unsigned __int8)_EDX;
  result = dword_C55A8;
  dword_C5598 = dword_C55A8;
  if ( dword_C55B4 != 0 )
  {
    dword_C5598 = dword_C55A8 | 0x100;
    return dword_C55A8 | 0x100;
  }
  return result;
}

