#include "page1.h"

#include <QLabel>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QCheckBox>
#include <QRadioButton>
#include <QPushButton>
#include <QLineEdit>
#include <QTableWidget>
#include <QStringList>

#include <iostream>
#include <utility>

static const double_t DSOL = 1408.00;                   // density of sun = 1408 kg/m^
static const double_t RSOL = 695700.0;                  // radius of sun = 695700 km
static const double_t MSOL = 1988500E24;                // mass of sun =  1.9885000 E30 kg
static const double_t AU2KM = 149597871.;                // 1 AU = 149,597,870     km

page1::page1(std::mt19937& gen, pGlobalProps pprops, QWidget* p) : QWidget(p), m_gen(gen)
{
  m_pProps = pprops;

  setupUI();
}

page1::~page1()
{

}

void page1::setupUI()
{
  // layout for overall page......
  QVBoxLayout* mainLayout = new QVBoxLayout(this);

  // layout for mass determination...
  QGroupBox* gbMass = new QGroupBox(QString("Primary Mass and Age"));
  QGridLayout* grid1 = new QGridLayout;

  m_edtStellarType = new QLineEdit;
  m_edtStellarType->setEnabled(false);
  m_edtMainMass = new QLineEdit();
  m_edtMainMass->setEnabled(false);
  m_edtMaxAge = new QLineEdit;
  m_edtMaxAge->setEnabled(false);

  grid1->addWidget(new QLabel("Stellar Type:"), 0, 0);
  grid1->addWidget(m_edtStellarType, 0, 1);
  grid1->addItem(new QSpacerItem(40, 16, QSizePolicy::Expanding), 0, 2);

  grid1->addWidget(new QLabel("Main star mass:"), 1, 0);
  grid1->addWidget(m_edtMainMass, 1, 1);
  grid1->addWidget(new QLabel("Solar masses"),1,2);

  grid1->addWidget(new QLabel("max age: "), 2, 0);
  grid1->addWidget(m_edtMaxAge, 2, 1);
  grid1->addWidget(new QLabel("billion of years"));
  
  gbMass->setLayout(grid1);

  // layout for system multiplicity
  QGroupBox* gbMulti = new QGroupBox(QString("System multiplicity"));
  QGridLayout* grid2 = new QGridLayout;

  m_edtCntCompanion = new QLineEdit;
  QStringList qsHeaders;
  qsHeaders << "name" << "mass" << "luminosity" << "eccentricity" << "min radius" << "max radius";
  m_tblSuns = new QTableWidget;
  m_tblSuns->setColumnCount(qsHeaders.size());
  m_tblSuns->setRowCount(4);
  m_tblSuns->setHorizontalHeaderLabels(qsHeaders);

  grid2->addWidget(new QLabel("Number of Companion stars:"), 0,0);
  grid2->addWidget(m_edtCntCompanion, 0, 1);
  grid2->addWidget(new QLabel("stars "), 0, 2);
  grid2->addWidget(m_tblSuns, 3, 0, 1, 3);

  gbMulti->setLayout(grid2);

  // TODO : determine primary properties: radius, density, luminosity, temperature, hull radius, HZ limits, Frost line
  QGroupBox* gbProps = new QGroupBox(QString("Primary Properties"));
  QGridLayout* grid3 = new QGridLayout;

  m_edtCutAge = new QLineEdit;
  m_edtCntCompanion = new QLineEdit;
  m_edtCurrentAge = new QLineEdit;
  m_edtRadius = new QLineEdit;
  m_edtDensity = new QLineEdit;
  m_edtLuminosity = new QLineEdit;
  m_edtTemperature = new QLineEdit;
  m_edtHillRadius = new QLineEdit;
  m_edtMinHZone = new QLineEdit;
  m_edtMaxHZone = new QLineEdit;
  m_edtFrostLine = new QLineEdit;
  m_edtOSL = new QLineEdit;
  m_edtMetallicity = new QLineEdit;

  grid3->addWidget(new QLabel("Radius:"), 0, 0);
  grid3->addWidget(m_edtRadius, 0, 1);
  grid3->addWidget(new QLabel("Sol radius"), 0, 2);
 
  grid3->addWidget(new QLabel("Density:"), 1, 0);
  grid3->addWidget(m_edtDensity, 1, 1);
  grid3->addWidget(new QLabel("kg / m^3"), 1, 2);
  
  grid3->addWidget(new QLabel("Luminosity:"), 2, 0);
  grid3->addWidget(m_edtLuminosity, 2, 1);
  grid3->addWidget(new QLabel("Sol Luminosity"), 2, 2);

  grid3->addWidget(new QLabel("Temperature:"), 3, 0);
  grid3->addWidget(m_edtTemperature, 3, 1);
  grid3->addWidget(new QLabel("degrees K"), 3, 2);

  grid3->addWidget(new QLabel("Inner System Limit:"), 4, 0);
  grid3->addWidget(m_edtHillRadius, 4, 1);
  grid3->addWidget(new QLabel("AU"), 4, 2);

  grid3->addWidget(new QLabel("Minimum Habitable Zone:"), 5, 0);
  grid3->addWidget(m_edtMinHZone, 5, 1);
  grid3->addWidget(new QLabel("AU"), 5, 2);

  grid3->addWidget(new QLabel("Maximum Habitable Zone:"), 6, 0);
  grid3->addWidget(m_edtMaxHZone, 6, 1);
  grid3->addWidget(new QLabel("AU"), 6, 2);

  grid3->addWidget(new QLabel("Frost  Line:"), 7, 0);
  grid3->addWidget(m_edtFrostLine, 7, 1);
  grid3->addWidget(new QLabel("AU"), 7, 2);

  grid3->addWidget(new QLabel("Outer System Limit:"), 8, 0);
  grid3->addWidget(m_edtOSL, 8, 1);
  grid3->addWidget(new QLabel("AU"), 8, 2);

  grid3->addWidget(new QLabel("Current Age:"), 9, 0);
  grid3->addWidget(m_edtCurrentAge, 9, 1);
  grid3->addWidget(new QLabel("Billion of Years"), 9, 2);

  grid3->addWidget(new QLabel("Metallicity:"), 10, 0);
  grid3->addWidget(m_edtMetallicity, 10, 1);
  grid3->addItem(new QSpacerItem(90, 16), 10, 2);

  gbProps->setLayout(grid3);

  QGroupBox* gbCtrls = new QGroupBox();
  QHBoxLayout* hbox = new QHBoxLayout();

  QSpacerItem* spacer = new QSpacerItem(200, 16, QSizePolicy::Expanding);
  m_btnGenerate = new QPushButton;
  m_btnGenerate->setText("Generate");

  hbox->addSpacerItem(spacer);
  hbox->addWidget(m_btnGenerate);

  gbCtrls->setLayout(hbox);

  // build final dialog layout
  mainLayout->addWidget(gbMass);
  mainLayout->addWidget(gbMulti);
  mainLayout->addWidget(gbProps);
  mainLayout->addWidget(gbCtrls);

  connect(m_btnGenerate, &QPushButton::clicked, this, &page1::generate);
}


void page1::onApply()
{

}

void page1::onInitData()
{

}

void page1::generate()
{
  (m_res.type).clear();
  m_tblSuns->setRowCount(0);  //m_tblSuns->clear();
  m_tblSuns->setRowCount(4);
  genMainMass();
  genCompanions();
  genMainDetails();
}


/*
 * from http://abyss.uoregon.edu/~js/ast122/lectures/lec26.html
 * in neighborhood of Sol, the sellar density is about 1 star per cubic parsec
 * at galactic core (about 100 parsec's from galactic center) density rises to 100 stars per cubic parsec
 *
 *
 * from https://www.youtube.com/watch?v=hG1of0MroM8
 * star colors from http://www.vendian.org/mncharity/dir3/starcolor/
 * we assume the density is 0.004 stars per cubic light year (1 parsec = 3.26 light years,
 *  class |  frequency |   mass, (solar masses) |   temperature, kelvin |  color  |range         |
 *    O   |  0.00003%  |      \ge 16            |   \ge 30,000          |  9BB0FF |    1 -     1 |
 *    B   |  0.13%     |      2.10 - 16         |   10,000 - 30,000     |  AABFFF |    2 -    15 |
 *    A   |  0.6%      |      1.40 - 2.10       |   7,500  - 10,000     |  CAD7FF |   16 -    76 |
 *    F   |  3%        |      1.04 - 1.40       |   6,000  -  7,500     |  F8F7FF |   76 -   376 |
 *    G   |  7.6%      |      0.80 - 1.04       |   5,200  -  6,000     |  FFF4EA |  376 -  1136 |
 *    K   |  12.1%     |      0.45 - 0.80       |   3,700  -  5,200     |  FFD2A1 | 1137 -  2347 |
 *    M   |  76.45%    |      0.08 - 0.45       |   2,400  -  3,700     |  FFCC6F | 2348 -  9995 |
 * dwarf  |            |     0.015 - 0.8        |     700  -  2,400     |  FF5200 | 9996 - 10000 |
 * 
 * 
 *  max age given by \tau = 10^{10}(\frac(M_{sun}/M_{star})^{2.5}
 *    see: Harwit, Martin, Astrophysical Concepts, 2nd Ed., Springer-Verlag, 1988.
 * 
 */

struct starType
{
  char     cls;
  std::pair<uint32_t, uint32_t> range;
  std::pair<double_t, double_t> massRange;
  uint32_t color;
};

std::array<starType, 8> starTypes = { {{ 'O',std::make_pair(1,    1), std::make_pair(16  , 99), 0x9BB0FF},
                                       { 'B',std::make_pair(2,   15), std::make_pair(2.1, 16), 0xAABFFF},
                                       { 'A',std::make_pair(16,   76), std::make_pair(1.40, 2.1), 0xCAD7FF},
                                       { 'F',std::make_pair(77,  377), std::make_pair(1.04, 1.40), 0xF8F7FF},
                                       { 'G',std::make_pair(378, 1136), std::make_pair(0.80, 1.04), 0xFFF4EA},
                                       { 'K',std::make_pair(1137, 2347), std::make_pair(0.45, 0.80), 0xFFD2A1},
                                       { 'M',std::make_pair(2348, 9995), std::make_pair(0.08, 0.45), 0xFFCC6F},
                                       { 'D',std::make_pair(9996,10000), std::make_pair(0.015,0.8), 0xFF5200}} };
void page1::genMainMass()             
{
  std::uniform_int_distribution<int>  D10000(1, 10000);
  std::uniform_int_distribution<int>  D100(1, 100);
  uint32_t roll1 = D10000(m_gen);
  uint32_t roll2 = D100(m_gen);

  // stars capable of supporting earth like: M, K, G
  if (m_pProps->earthLike)
  {    
    uint32_t roll3 = D100(m_gen);
    fprintf(stderr, "in function %s, roll2 is :%d, roll2 is %d\n", __FUNCTION__, roll2, roll3);

    if (roll2 <= 4) // pick G
    {
      m_res.type.append('G');
      
    }
    else if ((roll2 > 4) && (roll2 <= 60)) // pick K
    {
      m_res.type.append('K');
      m_res.mainMass = (0.80-0.45) * (static_cast<double_t>(roll3) / 100.0);
    }
    else if (roll2 > 61)                  // pick M
    {
      m_res.type.append('M');
      m_res.mainMass = (0.45-0.08) * (static_cast<double_t>(roll3) / 100.0);
    }
  }
  else
  {
    for (auto e : starTypes)
    {
      if ((e.range.first <= roll1) && (roll1 <= e.range.second))
      {
        if (m_res.type == 'D') m_res.type = "Dwarf";
        else
          m_res.type.append(e.cls);
          m_res.mainMass = e.massRange.first + (e.massRange.second - e.massRange.first) * (static_cast<double_t>(roll2)/100.0);

      }
    }
  }

  m_res.maxAge = 10 * pow(1 / m_res.mainMass, 2.5);                    // max age in billion of years
  uint32_t roll3 = D100(m_gen);

  if ((0 < m_res.maxAge) && (m_res.maxAge < 2.0)) m_res.curAge = 0.0 + (static_cast<double_t>(roll3) / 100.0) * 2.0;
  else if ((2.0 <= m_res.maxAge) && (m_res.maxAge < 5.0)) m_res.curAge = 2.0 + (static_cast<double_t>(roll3) / 100.0) * 3.0;
  else if ((5.0 <= m_res.maxAge) && (m_res.maxAge < 8.0)) m_res.curAge = 5.0 + (static_cast<double_t>(roll3) / 100.0) * 3.0;
  else if ((8.0 <= m_res.maxAge) && (m_res.maxAge < 9.5)) m_res.curAge = 8.0 + (static_cast<double_t>(roll3) / 100.0) * 1.5;
  else m_res.curAge = 9.5 + (static_cast<double_t>(roll3) / 100.0) * 4.0;
  
  m_res.luminosity = genLuminosity(m_res.mainMass);

  m_edtStellarType->setText(QString("%1").arg(m_res.type));
  m_edtMainMass->setText(QString("%1").arg(m_res.mainMass));
  m_edtMaxAge->setText(QString("%1").arg(m_res.maxAge));
  m_edtCurrentAge->setText(QString("%1").arg(m_res.curAge));

}

void page1::genCompanions()
{
  bool bMultiple = false;

  std::uniform_int_distribution<int> D6(1, 6);
  std::uniform_int_distribution<int> D100(1, 100);

  uint32_t roll1 = D6(m_gen) + D6(m_gen) + D6(m_gen);
  uint32_t roll2 = D100(m_gen);

  if (m_res.mainMass < 0.08)
  {
    if (roll1 > 14) bMultiple = true;
  }
  else if ((0.08 <= m_res.mainMass) && (m_res.mainMass < 0.70))
  {
    if (roll1 > 13) bMultiple = true;
  }
  else if ((0.70 <= m_res.mainMass) && (m_res.mainMass < 1.00))
  {
    if (roll1 > 12) bMultiple = true;
  }
  else if ((1.00 <= m_res.mainMass) && (m_res.mainMass < 1.30))
  {
    if (roll1 > 11) bMultiple = true;
  }
  else 
  {
    if (roll1 > 10) bMultiple = true;
  }
  
  m_res.nbrCompanions = 0;

  if (bMultiple)
  {
    if (roll2 <= 75) m_res.nbrCompanions = 1;                               // binary system
    else if ((76 <= roll2 ) && (95 <= roll2)) m_res.nbrCompanions = 2;      // tertiary system
    else m_res.nbrCompanions = 3;                                           // quaternary system
  }

  m_edtCntCompanion->setText(QString("%1").arg(m_res.nbrCompanions));

  // add primary star to the table
  uint32_t row = 0;
  QString name = QString("%1").arg("primary");
  m_tblSuns->setItem(row, 0, new QTableWidgetItem(QString("%1").arg(name)));
  m_tblSuns->setItem(row, 1, new QTableWidgetItem(QString("%1").arg(m_res.mainMass)));
  m_tblSuns->setItem(row, 2, new QTableWidgetItem(QString("%1").arg(m_res.luminosity)));

  m_res.m_comps[row] = std::tuple<QString, double_t, double_t, double_t, double_t, double_t>{name, m_res.mainMass, m_res.luminosity, 0.0, 0.0, 0.0};
  row++;

  
  typedef std::tuple<int, float> stellarSepTableEntry;
  std::array<stellarSepTableEntry, 16> stellarSepTbl;
  stellarSepTbl[ 0] = stellarSepTableEntry{ 3,   0.015 };
  stellarSepTbl[ 1] = stellarSepTableEntry{ 4,   0.15 };
  stellarSepTbl[ 2] = stellarSepTableEntry{ 5,   0.15 };
  stellarSepTbl[ 3] = stellarSepTableEntry{ 6,   1.5 };
  stellarSepTbl[ 4] = stellarSepTableEntry{ 7,   1.5 };
  stellarSepTbl[ 5] = stellarSepTableEntry{ 8,   1.5 };
  stellarSepTbl[ 6] = stellarSepTableEntry{ 9,  15.0 };
  stellarSepTbl[ 7] = stellarSepTableEntry{10,  15.0 };
  stellarSepTbl[ 8] = stellarSepTableEntry{11,  15.0 };
  stellarSepTbl[ 9] = stellarSepTableEntry{12,  15.0 };
  stellarSepTbl[10] = stellarSepTableEntry{13, 150.0 };
  stellarSepTbl[11] = stellarSepTableEntry{14, 150.0 };
  stellarSepTbl[12] = stellarSepTableEntry{15, 150.0 };
  stellarSepTbl[13] = stellarSepTableEntry{16,1500.0 };
  stellarSepTbl[14] = stellarSepTableEntry{17,1500.0 };
  stellarSepTbl[15] = stellarSepTableEntry{18,1500.0 };

  typedef std::tuple<int, float> eccentrictyTableEntry;
  std::array<eccentrictyTableEntry, 16> eccentrictyTable;
  eccentrictyTable[ 0] = eccentrictyTableEntry{ 3, 0.0 };
  eccentrictyTable[ 1] = eccentrictyTableEntry{ 4, 0.1 };
  eccentrictyTable[ 2] = eccentrictyTableEntry{ 5, 0.2 };
  eccentrictyTable[ 3] = eccentrictyTableEntry{ 6, 0.2 };
  eccentrictyTable[ 4] = eccentrictyTableEntry{ 7, 0.3 };
  eccentrictyTable[ 5] = eccentrictyTableEntry{ 8, 0.3 };
  eccentrictyTable[ 6] = eccentrictyTableEntry{ 9, 0.4 };
  eccentrictyTable[ 7] = eccentrictyTableEntry{10, 0.4 };
  eccentrictyTable[ 8] = eccentrictyTableEntry{11, 0.4 };
  eccentrictyTable[ 9] = eccentrictyTableEntry{12, 0.5 };
  eccentrictyTable[10] = eccentrictyTableEntry{13, 0.5 };
  eccentrictyTable[11] = eccentrictyTableEntry{14, 0.6 };
  eccentrictyTable[12] = eccentrictyTableEntry{15, 0.6 };
  eccentrictyTable[13] = eccentrictyTableEntry{16, 0.7 };
  eccentrictyTable[14] = eccentrictyTableEntry{17, 0.8 };
  eccentrictyTable[14] = eccentrictyTableEntry{18, 0.9 };

  if (m_res.nbrCompanions == 1)                          // case 1 - binary star system
  {
    double_t ecc, radius, minR, maxR;
    QString name = QString("%1-A").arg("primary");
    m_tblSuns->setItem(row, 0, new QTableWidgetItem(QString("%1").arg(name)));
    double_t mass = genCompanionMass(m_res.nbrCompanions, 1);
    m_tblSuns->setItem(row, 1, new QTableWidgetItem(QString("%1").arg(mass)));
    double_t lumin = genLuminosity(mass);
    m_tblSuns->setItem(row, 2, new QTableWidgetItem(QString("%1").arg(lumin)));
    uint32_t roll3 = D6(m_gen) + D6(m_gen) + D6(m_gen);
    for (auto r : stellarSepTbl)
    {
      if (roll3 == std::get<0>(r))
      {
        double_t pct = static_cast<double_t>(D100(m_gen)) / 100.0;
        radius = pct * std::get<1>(r);
        break;
      }
    }
    
    roll3 = D6(m_gen) + D6(m_gen) + D6(m_gen);
    for (auto r : eccentrictyTable)
    {
      if (roll3 == std::get<0>(r))
      {
        ecc = std::get<1>(r);
        minR = radius * (1 - ecc);
        maxR = radius * (1 + ecc);
        break;
      }
    }
    m_tblSuns->setItem(row, 3, new QTableWidgetItem(QString("%1").arg(ecc)));
    m_tblSuns->setItem(row, 4, new QTableWidgetItem(QString("%1").arg(minR)));
    m_tblSuns->setItem(row, 5, new QTableWidgetItem(QString("%1").arg(maxR)));

    m_res.m_comps[row] = std::tuple<QString, double_t, double_t, double_t, double_t, double_t>{ name, m_res.mainMass, m_res.luminosity, ecc, minR, maxR };

    row++;
  }
  else if (m_res.nbrCompanions == 2)                      // case 2 - trinary system
  {
    // treat primary and primary-A as binary with a 3D6 - 3 roll
    double_t ecc, radius, minR, maxR;
    QString name = QString("%1-A").arg("primary");
    m_tblSuns->setItem(row, 0, new QTableWidgetItem(QString("%1").arg(name)));
    double_t mass = genCompanionMass(m_res.nbrCompanions, 1);
    m_tblSuns->setItem(row, 1, new QTableWidgetItem(QString("%1").arg(mass)));
    double_t lumin = genLuminosity(mass);
    m_tblSuns->setItem(row, 2, new QTableWidgetItem(QString("%1").arg(lumin)));
    uint32_t roll3 = D6(m_gen) + D6(m_gen) + D6(m_gen) - 3;  if (roll3 < 3) roll3 = 3;
    for (auto r : stellarSepTbl)
    {
      if (roll3 == std::get<0>(r))
      {
        double_t pct = static_cast<double_t>(D100(m_gen)) / 100.0;
        radius = pct * std::get<1>(r);
        break;
      }
    }

    roll3 = D6(m_gen) + D6(m_gen) + D6(m_gen);
    for (auto r : eccentrictyTable)
    {
      if (roll3 = std::get<0>(r))
      {
        ecc = std::get<1>(r);
        minR = radius * (1 - ecc);
        maxR = radius * (1 + ecc);
        break;
      }
    }
    m_tblSuns->setItem(row, 3, new QTableWidgetItem(QString("%1").arg(ecc)));
    m_tblSuns->setItem(row, 4, new QTableWidgetItem(QString("%1").arg(minR)));
    m_tblSuns->setItem(row, 5, new QTableWidgetItem(QString("%1").arg(maxR)));

    m_res.m_comps[row] = std::tuple<QString, double_t, double_t, double_t, double_t, double_t>{ name, m_res.mainMass, m_res.luminosity, ecc, minR, maxR };
    row++;
    // treat primary-B with sep at least 3x binary pair
    name = QString("%1-B").arg("primary");
    m_tblSuns->setItem(row, 0, new QTableWidgetItem(QString("%1").arg(name)));
    mass = genCompanionMass(m_res.nbrCompanions, 2);
    m_tblSuns->setItem(row, 1, new QTableWidgetItem(QString("%1").arg(mass)));
    lumin = genLuminosity(mass);
    m_tblSuns->setItem(row, 2, new QTableWidgetItem(QString("%1").arg(lumin)));
    roll3 = D6(m_gen) + D6(m_gen) + D6(m_gen) + 3; if (roll3 > 18) roll3 = 18;
    for (auto r : stellarSepTbl)
    {
      if (roll3 == std::get<0>(r))
      {
        double_t pct = static_cast<double_t>(D100(m_gen)) / 100.0;
        radius = pct * std::get<1>(r);
        break;
      }
    }

    roll3 = D6(m_gen) + D6(m_gen) + D6(m_gen);
    for (auto r : eccentrictyTable)
    {
      if (roll3 = std::get<0>(r))
      {
        ecc = std::get<1>(r);
        minR = radius * (1 - ecc);
        maxR = radius * (1 + ecc);
        break;
      }
    }
    m_tblSuns->setItem(row, 3, new QTableWidgetItem(QString("%1").arg(ecc)));
    m_tblSuns->setItem(row, 4, new QTableWidgetItem(QString("%1").arg(minR)));
    m_tblSuns->setItem(row, 5, new QTableWidgetItem(QString("%1").arg(maxR)));

    m_res.m_comps[row] = std::tuple<QString, double_t, double_t, double_t, double_t, double_t>{ name, m_res.mainMass, m_res.luminosity, ecc, minR, maxR };

    row++;
  }
  else if (m_res.nbrCompanions == 3)                      // case 3 - quaternary system
  {

  }
}


void page1::genMainDetails()
{
  m_res.radius = genRadius(m_res.mainMass);
  m_res.density = genDensity(m_res.mainMass);
  m_res.temperature = genTemperature(m_res.mainMass);
  genHZ(m_res.mainMass, &m_res.minHZone, &m_res.maxHZone);
  m_res.rocheLimit = genRocheLimit(m_res.mainMass);
  m_res.frostLine = genFrostLine(m_res.mainMass);
  m_res.OSL = genOSL(m_res.mainMass);
  m_res.metallicity = genMetallicity();

  m_edtRadius->setText(QString("%1").arg(m_res.radius));
  m_edtDensity->setText(QString("%1").arg(m_res.density));
  m_edtLuminosity->setText(QString("%1").arg(m_res.luminosity));
  m_edtTemperature->setText(QString("%1").arg(m_res.temperature));
  m_edtHillRadius->setText(QString("%1").arg(m_res.rocheLimit));
  m_edtMinHZone->setText(QString("%1").arg(m_res.minHZone));
  m_edtMaxHZone->setText(QString("%1").arg(m_res.maxHZone));
  m_edtFrostLine->setText(QString("%1").arg(m_res.frostLine));
  m_edtOSL->setText(QString("%1").arg(m_res.OSL));
  m_edtMetallicity->setText(QString("%1").arg(m_res.metallicity));
}

                               
double_t page1::genCompanionMass(uint32_t stars, uint32_t ndx)
{
  double_t                               massComp=0.0;
  struct tblEntry {
    std::pair<uint32_t, uint32_t>        range;
    double_t                             pct;
  };
  std::array<tblEntry, 19>               massTable = {{{std::make_pair(01,04),0.05},
                                                       {std::make_pair(05, 8),0.10},
                                                       {std::make_pair(9,12),0.15},
                                                       {std::make_pair(13,16),0.20},
                                                       {std::make_pair(17,20),0.25},
                                                       {std::make_pair(21,24),0.30},
                                                       {std::make_pair(25,28),0.35},
                                                       {std::make_pair(29,31),0.40},
                                                       {std::make_pair(32,34),0.45},
                                                       {std::make_pair(35,38),0.50},
                                                       {std::make_pair(39,43),0.55},
                                                       {std::make_pair(44,48),0.60},
                                                       {std::make_pair(49,53),0.65},
                                                       {std::make_pair(54,58),0.70},
                                                       {std::make_pair(59,63),0.75},
                                                       {std::make_pair(64,69),0.80},
                                                       {std::make_pair(70,76),0.85},
                                                       {std::make_pair(77,86),0.90},
                                                       {std::make_pair(87,100),0.95}}};

  std::uniform_int_distribution<int>            D100(1, 100);
  uint32_t roll1 = D100(m_gen);
  
  if (stars == 2)            // binary system, companion a percent of primary mass
  {
    for (tblEntry entry : massTable)
    {
      if ((entry.range.first <= roll1) && (roll1 <= entry.range.second))
      {
        massComp = m_res.mainMass * entry.pct;
        if (massComp < 0.015) massComp = 0.015;
        break;
      }
    }
  }
  else if (stars == 3)       // tertiary system, companion-A a percent of primary mass; companion-B a percent of companion-A mass
  {
    if (ndx == 1)            // 'B' companion
    {
      for (tblEntry entry : massTable)
      {
        if ((entry.range.first <= roll1) && (roll1 <= entry.range.second))
        {
          massComp = m_res.mainMass * entry.pct;
          if (massComp < 0.015) massComp = 0.015;
          break;
        }
      } 
    }
    else if (ndx == 2)      // 'C' companion
    {
      for (tblEntry entry : massTable)
      {
        roll1 += 30;
        if (roll1 > 100) roll1 = 100;
        if ((entry.range.first <= roll1) && (roll1 <= entry.range.second))
        {
          if (massComp < 0.015) massComp = 0.015;
          break;
        }
      }
    }
  }
  else                      // quaternary system
  {
    if (ndx == 1)            // 'B' component
    {
      roll1 += 30;
      if (roll1 > 100) roll1 = 100;
      for (tblEntry entry : massTable)
      {
        if ((entry.range.first <= roll1) && (roll1 <= entry.range.second))
        {
          massComp = m_res.mainMass * entry.pct;
          if (massComp < 0.015) massComp = 0.015;
          break;
        }
      }
    }
    else if (ndx == 2)       // 'C' component
    {
      for (tblEntry entry : massTable)
      {
        if ((entry.range.first <= roll1) && (roll1 <= entry.range.second))
        {
          massComp = m_res.mainMass * entry.pct;
          if (massComp < 0.015) massComp = 0.015;
          break;
        }
      }
    }
    else if (ndx == 3)       // 'D' component
    {
      for (tblEntry entry : massTable)
      {
        if ((entry.range.first <= roll1) && (roll1 <= entry.range.second))
        {
          if (massComp < 0.015) massComp = 0.015;
          break;
        }
      }
    }
  }

  return massComp;
}


//
//void page1::onForceEarthLike()
//{
//
//}

double_t page1::genLuminosity(double_t mass)
{
  double_t lum = 0.0;

  if (mass < 0.43) lum = 0.23 * pow(mass, 2.3);
  else if (mass < 2) lum = pow(mass, 4);
  else lum = 1.4 * pow(mass, 3.5);

  //m_luminosity = lum;
  return lum;
}

// mass in solar masses, return radius in solar radii
double_t page1::genRadius(double_t mass)
{
  float r;

  if (mass < 1) r = pow(mass, 0.8);
  else r = pow(mass, 0.57);

  return r;
}

// mass in solar masses
double_t page1::genTemperature(double_t mass)
{
  float t;
  float r = genRadius(mass);
  float l = genLuminosity(mass);

  if (mass < 0.08)  return 1000;             // brown dwarf have surface temperature < 1000K
  if (mass > 90.0)  return 6000;             // red giants have a surface temperature ~4000K, blue giants ~13000K

  t = 5776 * pow((l / (r * r)), 0.25);

  return t;
}

void page1::genHZ(double_t mass, double_t* minHZ, double_t* maxHZ)
{
  double_t l = genLuminosity(mass);
  *minHZ = sqrt(l / 1.1);
  *maxHZ = sqrt(l / 0.53);
}

double_t page1::genDensity(double_t mass)
{
  double_t radius = genRadius(mass);
  return mass / powf(radius, 3);
}

// calculate roche limit for star
// mass in solar units, return value in AU.
double_t page1::genRocheLimit(double_t mass)
{
  float radius = genRadius(mass);
  float density = mass / powf(radius, 3);
  float isl = 2.455 * (RSOL * radius) * powf((density * DSOL) / 5400, 1.0f / 3) / AU2KM;

  return isl;
}

double_t page1::genFrostLine(double_t mass)
{
  float lumin = genLuminosity(mass);
  float fl = 4.85 * sqrt(lumin);

  return fl;
}

double_t page1::genOSL(double_t mass)
{

  return 4.5;
}

double_t page1::genMetallicity()
{
  std::uniform_int_distribution<int> D6(1, 6);

  double_t K = ((D6(m_gen) + D6(m_gen) + D6(m_gen)) / 10.0) * (1.2 - (m_res.curAge / 13.5));

  if (D6(m_gen) == 1)
  {
    K += 0.1 * (D6(m_gen) + D6(m_gen) + D6(m_gen));
    if (K > 3.0) K = 3.0;
  }

  return K;
}

