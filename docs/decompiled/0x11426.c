// sub_11426 @ 0x11426 size 0x83
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __thiscall sub_11426(void *this)
{
  unsigned int v1; // eax
  unsigned int v2; // edx
  unsigned int v3; // eax
  unsigned int v4; // eax
  unsigned int v5; // eax
  int v6; // edx
  __int16 result; // ax

  if ( *(_DWORD *)this != 0 )
  {
    v1 = *(_DWORD *)(*(_DWORD *)this + 4);
    if ( *((_DWORD *)this + 3) > v1 )
      *((_DWORD *)this + 3) = v1;
    v2 = *((_DWORD *)this + 2);
    if ( v2 != 0 )
    {
      v3 = *((_DWORD *)this + 3);
      if ( v2 > v3 )
        *((_DWORD *)this + 2) = v3;
    }
    else
    {
      *((_DWORD *)this + 2) = 1;
    }
    v4 = *((_DWORD *)this + 2);
    if ( *((_DWORD *)this + 1) > v4 )
      *((_DWORD *)this + 1) = v4;
    if ( v4 - *((_DWORD *)this + 1) < 6 )
      *((_BYTE *)this + 29) = 1;
  }
  v5 = *((_DWORD *)this + 4);
  v6 = 3000;
  if ( v5 < 0xBB8 || (v6 = (int)sub_13880, v5 > (unsigned int)sub_13880) )
    *((_DWORD *)this + 4) = v6;
  if ( *((_BYTE *)this + 30) > 0x7Fu )
    *((_BYTE *)this + 30) = 127;
  result = *((_WORD *)this + 10);
  if ( result >= -1200 )
  {
    if ( result > 1200 )
      *((_WORD *)this + 10) = 1200;
  }
  else
  {
    *((_WORD *)this + 10) = -1200;
  }
  return result;
}

