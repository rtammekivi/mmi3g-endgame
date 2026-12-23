/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _ZN18CGMapCollisionCellD1Ev=0x092a0af8 _ZN18CGMapCollisionGridD1Ev=0x092a0bd0 */
class CGMapCollisionCell {
public:
    ~CGMapCollisionCell();

private:
    char **m_rows;
    int m_4[4];
    int m_rowCount;
};

CGMapCollisionCell::~CGMapCollisionCell()
{
    if (m_rows) {
        for (int i = m_rowCount - 1; i >= 0; i--) {
            if (m_rows[i])
                delete[] m_rows[i];
        }
        delete[] m_rows;
        m_rows = 0;
    }
}

class CGMapCollisionGrid {
public:
    ~CGMapCollisionGrid();

private:
    int m_0[7];
    CGMapCollisionCell *m_cells[13][13];
};

CGMapCollisionGrid::~CGMapCollisionGrid()
{
    for (int row = 12; row >= 0; row--) {
        for (int column = 12; column >= 0; column--) {
            if (m_cells) {
                delete m_cells[row][column];
                m_cells[row][column] = 0;
            }
        }
    }
}
