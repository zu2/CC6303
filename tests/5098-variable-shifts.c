static unsigned int left(unsigned int value, unsigned int count)
{
    return value << count;
}

static unsigned int right(unsigned int value, unsigned int count)
{
    return value >> count;
}

static const unsigned int left_expected[16] = {
    0xA55BU, 0x4AB6U, 0x956CU, 0x2AD8U,
    0x55B0U, 0xAB60U, 0x56C0U, 0xAD80U,
    0x5B00U, 0xB600U, 0x6C00U, 0xD800U,
    0xB000U, 0x6000U, 0xC000U, 0x8000U
};

static const unsigned int right_expected[16] = {
    0xA55BU, 0x52ADU, 0x2956U, 0x14ABU,
    0x0A55U, 0x052AU, 0x0295U, 0x014AU,
    0x00A5U, 0x0052U, 0x0029U, 0x0014U,
    0x000AU, 0x0005U, 0x0002U, 0x0001U
};

int main(void)
{
    unsigned int count;
    for (count = 0; count < 16; ++count) {
        if (left(0xA55BU, count) != left_expected[count])
            return 1;
        if (right(0xA55BU, count) != right_expected[count])
            return 2;
    }
    return 0;
}
