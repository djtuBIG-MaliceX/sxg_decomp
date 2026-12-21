// sub_20394 @ 0x20394 size 0x83
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_20394(unsigned __int8 a1)
{
  int result; // eax
  void *v2; // edi
  int v3; // ecx

  result = a1;
  if ( a1 == 0 )
  {
    v2 = (void *)dword_CBB98;
    goto LABEL_16;
  }
  result = a1 - 1;
  if ( a1 == 1 )
  {
    v2 = (void *)dword_CBB9C;
    if ( dword_CBB9C == 0 )
      return result;
    v3 = 0x2000;
    goto LABEL_18;
  }
  result = a1 - 2;
  if ( a1 == 2 )
  {
    v2 = (void *)dword_CBBA0;
LABEL_16:
    if ( v2 == nullptr )
      return result;
    v3 = 0x8000;
    goto LABEL_18;
  }
  result = a1 - 15;
  if ( a1 == 15 || (result = a1 - 255, a1 == 255) )
  {
    if ( dword_CBB98 != 0 )
    {
      result = 0;
      memset((void *)dword_CBB98, 0, 0x20000u);
    }
    if ( dword_CBB9C != 0 )
    {
      result = 0;
      memset((void *)dword_CBB9C, 0, 0x8000u);
    }
    v2 = (void *)dword_CBBA0;
    if ( dword_CBBA0 != 0 )
    {
      v3 = 0x8000;
LABEL_18:
      memset(v2, 0, 4 * v3);
      return 0;
    }
  }
  return result;
}

