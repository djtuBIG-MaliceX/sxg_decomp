// sub_36971 @ 0x36971 size 0x128
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_36971(int a1, int a2, int a3)
{
  int result; // eax
  bool v4; // zf
  __int16 v5; // cx
  char *v6; // ecx

  result = a1;
  v4 = *(_BYTE *)(a1 + 5) == 0;
  *(_WORD *)(a1 + 56) = 0;
  if ( v4 )
  {
    *(_WORD *)(a1 + 24) = 0;
    *(_WORD *)(a1 + 22) = 0;
    *(_BYTE *)(a1 + 136) = 0;
  }
  else
  {
    v5 = (unsigned __int8)byte_50D18[*(unsigned __int8 *)(a2 + 15)]
       * (*(unsigned __int8 *)(a1 + 138) - *(unsigned __int8 *)(a1 + 137));
    if ( *(_BYTE *)(*(_DWORD *)(a1 + 36) + 97) == 0 || *(_BYTE *)(a3 + 15) != 0 )
    {
      if ( *(_BYTE *)(a1 + 140) == 1 )
      {
        *(_WORD *)(a1 + 24) = 0;
        *(_WORD *)(a1 + 22) = 0;
      }
      else
      {
        *(_WORD *)(a1 + 24) = v5;
        *(_WORD *)(a1 + 22) = v5;
      }
    }
    else if ( *(_BYTE *)(a3 + 16) != 0 )
    {
      if ( *(_BYTE *)(a1 + 140) == 1 )
      {
        *(_WORD *)(a1 + 22) = 0;
        *(_WORD *)(a1 + 24) = word_D3A98[74 * *(__int16 *)(a3 + 2 * *(__int16 *)(a3 + 22) + 18)] - v5;
      }
      else
      {
        *(_WORD *)(a1 + 22) = v5;
        *(_WORD *)(a1 + 24) = word_D3A98[74 * *(__int16 *)(a3 + 2 * *(__int16 *)(a3 + 22) + 18)];
      }
    }
    else
    {
      if ( *(_BYTE *)(a1 + 140) == 1 )
      {
        *(_WORD *)(a1 + 24) = -v5;
        *(_WORD *)(a1 + 22) = 0;
      }
      else
      {
        *(_WORD *)(a1 + 24) = 0;
        *(_WORD *)(a1 + 22) = v5;
      }
      if ( *(_BYTE *)(a1 + 139) == 0 )
      {
        v6 = (char *)&unk_D3A80 + 148 * *(__int16 *)(a3 + 2 * *(__int16 *)(a3 + 22) + 18);
        *(_WORD *)(a1 + 24) += *((_WORD *)v6 + 12) - *((_WORD *)v6 + 11);
      }
    }
    *(_BYTE *)(a1 + 136) = *(_BYTE *)(a1 + 5);
  }
  return result;
}

