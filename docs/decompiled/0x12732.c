// sub_12732 @ 0x12732 size 0x65
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_12732(int a1, int a2)
{
  int v2; // ebx
  unsigned int v3; // edx
  int v4; // eax

  v2 = 0;
  *(_DWORD *)(a1 + 120) = 0;
  *(_DWORD *)(a1 + 124) = 0;
  *(_DWORD *)(a1 + 128) = 0;
  *(_DWORD *)(a1 + 132) = 0;
  if ( a2 >= 0 )
  {
    if ( a2 <= 2 )
    {
      v4 = sub_10DA0(*(_DWORD **)(a1 + 40));
    }
    else
    {
      if ( a2 != 3 )
        goto LABEL_10;
      v3 = *(_DWORD *)(a1 + 60);
      if ( v3 == 0 || *(_DWORD *)(a1 + 56) == 0 )
        goto LABEL_9;
      v4 = sub_10D76(*(_DWORD **)(a1 + 40), v3, *(_DWORD *)(a1 + 56));
    }
    if ( v4 < 0 )
LABEL_9:
      v2 = -1073741823;
  }
LABEL_10:
  *(_DWORD *)(a1 + 72) = a2;
  return v2;
}

