// sub_126D0 @ 0x126d0 size 0x62
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_126D0(int a1, _DWORD *a2, int *a3)
{
  int *v3; // eax
  int v4; // eax

  if ( sub_12528(a2, dword_4027C) || sub_12528(a2, dword_40954) || sub_12528(a2, dword_40944) )
  {
    v3 = a3;
    *a3 = a1 - 4;
  }
  else
  {
    v3 = a3;
    *a3 = 0;
  }
  v4 = *v3;
  if ( v4 == 0 )
    return -1073741811;
  (*(void (__stdcall **)(int))(*(_DWORD *)v4 + 4))(v4);
  return 0;
}

