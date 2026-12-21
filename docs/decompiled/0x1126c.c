// sub_1126C @ 0x1126c size 0xeb
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __thiscall sub_1126C(void *this)
{
  int v1; // eax
  int v2; // eax
  __int16 v3; // ax
  int v4; // eax
  __int16 v5; // ax
  __int16 v6; // ax
  __int16 result; // ax

  v1 = *((_DWORD *)this + 1);
  if ( v1 > 0 )
  {
LABEL_5:
    *(_DWORD *)this = 1764000;
    goto LABEL_6;
  }
  if ( v1 >= 0 )
  {
    if ( *(_DWORD *)this <= 0x1AEAA0u )
      goto LABEL_7;
    goto LABEL_5;
  }
  *(_DWORD *)this = 0;
LABEL_6:
  *((_DWORD *)this + 1) = 0;
LABEL_7:
  v2 = *((_DWORD *)this + 3);
  if ( v2 > 0 )
  {
LABEL_11:
    *((_DWORD *)this + 2) = 1764000;
    goto LABEL_12;
  }
  if ( v2 >= 0 )
  {
    if ( *((_DWORD *)this + 2) <= 0x1AEAA0u )
      goto LABEL_13;
    goto LABEL_11;
  }
  *((_DWORD *)this + 2) = 0;
LABEL_12:
  *((_DWORD *)this + 3) = 0;
LABEL_13:
  v3 = *((_WORD *)this + 14);
  if ( v3 >= 0 )
  {
    if ( v3 > 1000 )
      *((_WORD *)this + 14) = 1000;
  }
  else
  {
    *((_WORD *)this + 14) = 0;
  }
  v4 = *((_DWORD *)this + 5);
  if ( v4 > 0 )
  {
LABEL_21:
    *((_DWORD *)this + 4) = 1764000;
    goto LABEL_22;
  }
  if ( v4 >= 0 )
  {
    if ( *((_DWORD *)this + 4) <= 0x1AEAA0u )
      goto LABEL_23;
    goto LABEL_21;
  }
  *((_DWORD *)this + 4) = 0;
LABEL_22:
  *((_DWORD *)this + 5) = 0;
LABEL_23:
  v5 = *((_WORD *)this + 15);
  if ( v5 >= -1200 )
  {
    if ( v5 > 1200 )
      *((_WORD *)this + 15) = 1200;
  }
  else
  {
    *((_WORD *)this + 15) = -1200;
  }
  v6 = *((_WORD *)this + 13);
  if ( v6 >= -12000 )
  {
    if ( v6 > 12000 )
      *((_WORD *)this + 13) = 12000;
  }
  else
  {
    *((_WORD *)this + 13) = -12000;
  }
  result = *((_WORD *)this + 12);
  if ( result >= -12000 )
  {
    if ( result > 12000 )
      *((_WORD *)this + 12) = 12000;
  }
  else
  {
    *((_WORD *)this + 12) = -12000;
  }
  return result;
}

