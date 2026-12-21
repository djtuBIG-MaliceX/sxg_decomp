// sub_13022 @ 0x13022 size 0xc0
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_13022(int a1)
{
  int v1; // ebx
  _DWORD *v2; // edi

  if ( (*(_BYTE *)(a1 + 17) & 2) != 0 )
    return sub_12E9C((_DWORD *)a1, 513);
  v1 = sub_12908((_DWORD *)a1, 4u, 2);
  if ( v1 >= 0 )
  {
    v2 = **(_DWORD ***)(a1 + 12);
    if ( sub_12528(v2, dword_4025C) || sub_12528(v2, dword_4024C) || sub_12528(v2, dword_4023C) )
    {
      **(_DWORD **)(a1 + 32) = 0;
    }
    else if ( sub_12528(v2, dword_4022C) || sub_12528(v2, dword_4021C) || sub_12528(v2, dword_4020C) )
    {
      **(_DWORD **)(a1 + 32) = 1;
    }
    else
    {
      *(_DWORD *)(a1 + 28) = 0;
      v1 = -1073741823;
    }
    if ( v1 >= 0 )
      *(_DWORD *)(a1 + 28) = 4;
  }
  return v1;
}

