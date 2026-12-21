// sub_1826A @ 0x1826a size 0x21e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1826A(int a1, unsigned int a2, char *a3)
{
  int v4; // edi

  if ( a1 == 0 )
    return -1;
  v4 = 0;
  if ( a2 <= 0x391 )
  {
    switch ( a2 )
    {
      case 2u:
        *((_BYTE *)&dword_6E0F0 + a1 + 3) &= ~0x40u;
        if ( a3 != nullptr )
          *(int *)((char *)&dword_6E0F0 + a1) |= 0x40000000u;
        sub_16226(a1);
        return v4;
      case 3u:
        *((_BYTE *)&dword_6E0F0 + a1 + 3) &= ~8u;
        if ( a3 != nullptr )
          *(int *)((char *)&dword_6E0F0 + a1) |= 0x8000000u;
        return v4;
      case 5u:
        sub_178F9((int)a3, 1);
        return v4;
      case 6u:
        if ( sub_1618F((int)a3, 0) == 0 )
          return -1;
        sub_3058C();
        sub_18010(0, a1, 0, 0, 0);
        return v4;
      case 0x385u:
        return sub_1796E();
      case 0x386u:
        v4 = *(_DWORD *)((char *)&unk_6E0C4 + a1);
        *(_DWORD *)((char *)&unk_6E0C4 + a1) = 0;
        return v4;
      case 0x387u:
        return sub_1789E(0);
      case 0x388u:
        return sub_27D12(3);
      case 0x389u:
        return *(int *)((char *)&dword_6E0B8 + a1);
      case 0x38Eu:
        return sub_17715(4);
      case 0x38Fu:
        return sub_17715(5);
      case 0x390u:
        return sub_17715(6);
      case 0x391u:
        return sub_1781B(4);
      default:
        return v4;
    }
  }
  if ( a2 > 0x3B7 )
  {
    if ( a2 != 952 )
    {
      switch ( a2 )
      {
        case 0x3D4u:
          *(int *)((char *)&dword_6E0F4 + a1) = (int)a3;
          break;
        case 0x3D5u:
          *(int *)((char *)&dword_6E0F8 + a1) = (int)a3;
          break;
        case 0x3D6u:
          sub_16708(*(int **)((char *)&dword_6E0F4 + a1), *(_DWORD **)((char *)&dword_6E0F8 + a1), (unsigned int)a3);
          break;
        case 0x3DEu:
          strcpy(a3, "Nov 27 2001 11:26:52");
          break;
        default:
          break;
      }
      return v4;
    }
    return sub_27CF1();
  }
  switch ( a2 )
  {
    case 0x392u:
      return sub_1781B(0);
    case 0x393u:
      return sub_17798(0);
    case 0x398u:
      sub_18149(a1, (int)a3, 1);
      return v4;
    case 0x399u:
      return *(unsigned int *)((char *)&dword_6E0F0 + a1) >> 31;
    case 0x3B6u:
      return sub_17920(0, 0);
    case 0x3B7u:
      return sub_17947(0, 0);
    default:
      return v4;
  }
}

