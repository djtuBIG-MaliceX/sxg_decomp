// sub_3614D @ 0x3614d size 0x47
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_3614D(int a1)
{
  __int16 v1; // ax

  if ( *(_BYTE *)(a1 + 3) != 1 && *(_BYTE *)(a1 + 9) == 0 )
  {
    sub_36129(*(_DWORD *)(a1 + 44), a1, *(_BYTE *)(*(_DWORD *)(a1 + 44) + 46), *(_BYTE *)(*(_DWORD *)(a1 + 36) + 26));
    if ( *(_WORD *)(a1 + 70) > *(_WORD *)(a1 + 72) )
    {
      v1 = *(_WORD *)(a1 + 74);
      if ( v1 != (__int16)0x8000 )
        *(_WORD *)(a1 + 74) = -v1;
    }
  }
}

