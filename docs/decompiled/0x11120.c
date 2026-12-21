// sub_11120 @ 0x11120 size 0xad
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __thiscall sub_11120(void *this)
{
  int v1; // edx
  int v2; // eax
  bool v3; // cc
  __int16 v4; // ax
  __int16 v5; // ax
  __int16 v6; // ax
  __int16 result; // ax

  v1 = 64;
  if ( *(int *)this < 64 || (v1 = 7600, *(int *)this > 7600) )
    *(_DWORD *)this = v1;
  v2 = *((_DWORD *)this + 3);
  v3 = v2 <= 0;
  if ( v2 <= 0 )
  {
    if ( v2 < 0 )
    {
      *((_DWORD *)this + 2) = 0;
LABEL_11:
      *((_DWORD *)this + 3) = 0;
      goto LABEL_12;
    }
    v3 = v2 <= 0;
  }
  if ( !v3 || *((_DWORD *)this + 2) > (unsigned int)&unk_6BAA8 )
  {
    *((_DWORD *)this + 2) = &unk_6BAA8;
    goto LABEL_11;
  }
LABEL_12:
  v4 = *((_WORD *)this + 10);
  if ( v4 >= -1200 )
  {
    if ( v4 > 1200 )
      *((_WORD *)this + 10) = 1200;
  }
  else
  {
    *((_WORD *)this + 10) = -1200;
  }
  v5 = *((_WORD *)this + 8);
  if ( v5 >= -1200 )
  {
    if ( v5 > 1200 )
      *((_WORD *)this + 8) = 1200;
  }
  else
  {
    *((_WORD *)this + 8) = -1200;
  }
  v6 = *((_WORD *)this + 11);
  if ( v6 >= -1200 )
  {
    if ( v6 > 1200 )
      *((_WORD *)this + 11) = 1200;
  }
  else
  {
    *((_WORD *)this + 11) = -1200;
  }
  result = *((_WORD *)this + 9);
  if ( result >= -1200 )
  {
    if ( result > 1200 )
      *((_WORD *)this + 9) = 1200;
  }
  else
  {
    *((_WORD *)this + 9) = -1200;
  }
  return result;
}

