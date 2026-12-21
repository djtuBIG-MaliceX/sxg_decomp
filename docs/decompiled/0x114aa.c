// sub_114AA @ 0x114aa size 0x70
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_114AA(int *this)
{
  int result; // eax
  bool v2; // zf
  int v3; // edx
  int v4; // eax
  unsigned int v5; // esi
  int v6; // edx
  int v7; // eax

  result = *this;
  if ( *this != 0 )
  {
    v2 = *((_BYTE *)this + 29) == 0;
    *(this + 3) = *(_DWORD *)(result + 4);
    *(this + 4) = *(_DWORD *)(result + 8);
    *((_BYTE *)this + 28) = *(_BYTE *)(result + 32);
    if ( v2 )
    {
      v5 = *(this + 3);
      if ( *(this + 1) >= v5 )
        *(this + 1) = 0;
      v2 = (*(_BYTE *)(result + 32) & 1) == 0;
      v6 = *(this + 1);
      v7 = *(_DWORD *)(result + 20);
      if ( v2 )
        *(_BYTE *)(v5 + v7 - 1) = *(_BYTE *)(v7 + v6);
      else
        *(_WORD *)(v7 + 2 * v5 - 2) = *(_WORD *)(v7 + 2 * v6);
    }
    else
    {
      --*(this + 3);
      v2 = (*(_BYTE *)(result + 32) & 1) == 0;
      v3 = *(this + 3);
      v4 = *(_DWORD *)(result + 20);
      if ( v2 )
        *(_BYTE *)(v3 + v4) = 0;
      else
        *(_WORD *)(v4 + 2 * v3) = 0;
    }
    sub_11426(this);
    return 1;
  }
  return result;
}

