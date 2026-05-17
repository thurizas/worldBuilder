#include "constants.h"
#include "logger.h"
#include "page0.h"
#include "page1.h"
#include "page2.h"

#include <QStackedWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
//#include <QCheckBox>
//#include <QRadioButton>
#include <QPushButton>
#include <QLineEdit>
#include <QTableWidget>
#include <QStringList>

page2::page2(std::mt19937& gen, pGlobalProps pprops, QStackedWidget* sw, QWidget* p) : QWidget(p), m_gen(gen)
{
  m_pProps = pprops;
  m_stack = sw;                // get pointer to owning stackedwidget control.

  setupUI();
}

page2::~page2()
{

}



void page2::setupUI()
{
  // layout for overall page......
  QVBoxLayout* mainLayout = new QVBoxLayout(this);

  // layout for mass determination...
  QGroupBox* gbDisk = new QGroupBox(QString("Protoplanerary Disk"));
  QGridLayout* grid1 = new QGridLayout;

  m_edtPlanetesimalMass = new QLineEdit;
  m_edtDiskInnerEdge = new QLineEdit;
  m_edtFormationIceLine = new QLineEdit;
  m_edtSlowAccretionLine = new QLineEdit;
  m_edtForbiddenZone = new QLineEdit;

  grid1->addWidget(new QLabel("Planetesimal Mass:"), 0, 0);
  grid1->addWidget(m_edtPlanetesimalMass, 0, 1);
  grid1->addItem(new QSpacerItem(50, 16), 0, 2);

  grid1->addWidget(new QLabel("Disk Inner Edge"), 1, 0);
  grid1->addWidget(m_edtDiskInnerEdge, 1, 1);
  grid1->addWidget(new QLabel("AU"), 1, 2);

  grid1->addWidget(new QLabel("Formation Ice Line"), 2, 0);
  grid1->addWidget(m_edtFormationIceLine, 2, 1);
  grid1->addWidget(new QLabel("AU"), 2, 2);

  grid1->addWidget(new QLabel("Slow Accretion Line"), 3, 0);
  grid1->addWidget(m_edtSlowAccretionLine, 3, 1);
  grid1->addWidget(new QLabel("AU"), 3, 2);

  grid1->addWidget(new QLabel("Forbidden Zone"), 4, 0);
  grid1->addWidget(m_edtForbiddenZone, 4, 1);
  grid1->addWidget(new QLabel("AU"), 4, 2);

  gbDisk->setLayout(grid1);

  QGroupBox* gbOrbits = new QGroupBox(QString("Orbits"));
  QGridLayout* grid2 = new QGridLayout;
  
  m_tblOrbits = new QTableWidget;
  QStringList qsHeaders;
  qsHeaders << "nbr" << "radius" << "planet" << "notes";
  m_tblOrbits = new QTableWidget;
  m_tblOrbits->setColumnCount(qsHeaders.size());
  m_tblOrbits->setRowCount(17);
  m_tblOrbits->setHorizontalHeaderLabels(qsHeaders);


  grid2->addWidget(m_tblOrbits, 0, 0, 1, 3);
  gbOrbits->setLayout(grid2);

  QGroupBox* gbCtrls = new QGroupBox();
  QHBoxLayout* hbox = new QHBoxLayout();

  QSpacerItem* spacer = new QSpacerItem(200, 16, QSizePolicy::Expanding);
  m_btnGenerate = new QPushButton;
  m_btnGenerate->setText("Generate");

  hbox->addSpacerItem(spacer);
  hbox->addWidget(m_btnGenerate);

  gbCtrls->setLayout(hbox);

  // build final dialog layout
  mainLayout->addWidget(gbDisk);
  mainLayout->addWidget(gbOrbits);
  mainLayout->addWidget(gbCtrls);

  connect(m_btnGenerate, &QPushButton::clicked, this, &page2::generate);
}

void page2::generate()
{
  m_pPrim = dynamic_cast<page1*>(m_stack->widget(1))->getprimaryProps();    

  m_tblOrbits->setRowCount(0);  
  m_tblOrbits->setRowCount(17);
  genDisk();
  genOrbits();
}

void page2::genDisk()
{
  std::uniform_int_distribution<int> D6(1, 6);

  uint32_t roll1 = D6(m_gen) + D6(m_gen) + D6(m_gen);
  uint32_t roll2 = D6(m_gen) + D6(m_gen);


  typedef std::tuple<int, double_t, double_t>  row;

  std::array<row, 16>  massTable;

  massTable[0]  = row{  3,0.25,-6.0 };
  massTable[1]  = row{  4,0.32,-5.0 };
  massTable[2]  = row{  5,0.40,-4.0 };
  massTable[3]  = row{  6,0.50,-3.0 };
  massTable[4]  = row{  7,0.60,-2.0 };
  massTable[5]  = row{  8,0.70,-1.0 };
  massTable[6]  = row{  9,0.80, 0.0 };
  massTable[7]  = row{ 10, 1.0, 0.0 };
  massTable[8]  = row{ 11, 1.0, 0.0 };
  massTable[9]  = row{ 12, 1.2, 0.0 };
  massTable[10] = row{ 13, 1.4, 1.0 };
  massTable[11] = row{ 14, 1.7, 2.0 };
  massTable[12] = row{ 15, 2.0, 3.0 };
  massTable[13] = row{ 16, 2.5, 4.0 };
  massTable[14] = row{ 17, 3.2, 5.0 };
  massTable[15] = row{ 18, 4.0, 6.0 };

  for (row r : massTable)
  {
    if (roll1 == std::get<0>(r))
    {
      m_diskMassFactor = std::get<1>(r);
      m_diskMassModifier = std::get<2>(r);
      break;
    }
  }

  // (1) cal planetesimal mass, P = D*M*K; D := diskMassFactor, M := mass of primary, K:= metallicity
  m_planetesimalMass = m_diskMassFactor * m_pPrim->mainMass * m_pPrim->metallicity;
  m_edtPlanetesimalMass->setText(QString("%1").arg(m_planetesimalMass));

  // (2) cal disk inner edge (2D6)*0.005 * (M)^{1/3}
  m_diskInnerEdge = roll2 * 0.005 * pow(m_pPrim->mainMass, 1 / 3);
  m_edtDiskInnerEdge->setText(QString("%1").arg(m_diskInnerEdge));

  // (3) cal formation ice line
  m_formationIceLine = 4.0 * sqrt(m_pPrim->luminosity);
  m_edtFormationIceLine->setText(QString("%1").arg(m_formationIceLine));

  // (4) cal slow-accretion line
  m_slowAccretionLine = 20 * pow(m_pPrim->mainMass, 1 / 3);
  m_edtSlowAccretionLine->setText(QString("%1").arg(m_slowAccretionLine));

  // (5) cal forbiddenZone
  m_forbiddenZone = 0.0;
  if (m_pPrim->nbrCompanions > 0)
  {
    // need the orbital radius of the companions,
    // use 1/3 of radius of nearest star
  }

  m_edtForbiddenZone->setText(QString("%1").arg(m_forbiddenZone));

}


void page2::genOrbits()
{
  std::uniform_int_distribution<int> D6(1, 6);

  double_t radiusBase = sqrt(m_pPrim->luminosity);
  std::array<double_t, 17> radiusFactor = { 0.0, 0.6, 0.8, 1.2,1.8,2.7,4.0,6.0,9.0,13.5,20.0,30.0,45.0,68.0,100.0,150.0,220.0 };

  // (1) generate potential orbits based on a simplification of Titus-Bode law
  for (uint32_t row = 0; row < 17; row++)
  {
    //qsHeaders << "nbr" << "radius" << "notes";
    m_tblOrbits->setItem(row, 0, new QTableWidgetItem(QString("%1").arg(row)));
    if (row == 0)
    {
      m_tblOrbits->setItem(row, 1, new QTableWidgetItem(QString("%1").arg(m_diskInnerEdge)));
      m_tblOrbits->setItem(row, 3, new QTableWidgetItem(QString("inner system limit")));
    }
    else
    {
      m_tblOrbits->setItem(row, 1, new QTableWidgetItem(QString("%1").arg(radiusBase * radiusFactor[row])));
    }
  }

  // (2) remove illegal orbits (a) orbits inside the ISL, (b) orbits in the forbidden zone
  for (uint32_t row = 1; row < 17; row++)
  {
    double radius = m_tblOrbits->item(row, 1)->text().toDouble();
    if (radius <= m_diskInnerEdge)
    {
      m_tblOrbits->setItem(row, 3, new QTableWidgetItem(QString("invalid - inside ISL")));
    }

    if (radius >= m_slowAccretionLine)
    {
      m_tblOrbits->setItem(row, 3, new QTableWidgetItem(QString("invalid - outside slow accretion line")));
    }

    if (m_pPrim->nbrCompanions >= 1)                    // we have a multiple star system
    {
      if (radius <= m_forbiddenZone)
      {
        m_tblOrbits->setItem(row, 3, new QTableWidgetItem(QString("invalid - in forbidden zone")));
      }
    }

    if (row == 6)
      m_tblOrbits->setItem(row, 3, new QTableWidgetItem(QString("frost line")));

    if ((m_pPrim->minHZone <= radius) && radius <= m_pPrim->maxHZone)
      m_tblOrbits->setItem(row, 3, new QTableWidgetItem(QString("in habitable zone")));
  }

  // step 10 - disk instability
  typedef std::tuple<int, int, int> diskInstabilityTblEntry;
  std::array<diskInstabilityTblEntry, 16> diskInstabilityTbl;
  diskInstabilityTbl[0] =  diskInstabilityTblEntry{ 3, 13, 1 };
  diskInstabilityTbl[1] =  diskInstabilityTblEntry{ 4, 13, 1 };
  diskInstabilityTbl[2] =  diskInstabilityTblEntry{ 5, 13, 1 };
  diskInstabilityTbl[3] =  diskInstabilityTblEntry{ 6, 12, 1 };
  diskInstabilityTbl[4] =  diskInstabilityTblEntry{ 7, 12, 1 };
  diskInstabilityTbl[5] =  diskInstabilityTblEntry{ 8, 11, 1 };
  diskInstabilityTbl[6] =  diskInstabilityTblEntry{ 9, 11, 1 };
  diskInstabilityTbl[7] =  diskInstabilityTblEntry{10, 10, 1 };
  diskInstabilityTbl[8] =  diskInstabilityTblEntry{11, 10, 1 };
  diskInstabilityTbl[9] =  diskInstabilityTblEntry{12, 9, 2 };
  diskInstabilityTbl[10] = diskInstabilityTblEntry{13, 9, 2 };
  diskInstabilityTbl[11] = diskInstabilityTblEntry{14, 8, 3 };
  diskInstabilityTbl[12] = diskInstabilityTblEntry{15, 8, 3 };
  diskInstabilityTbl[13] = diskInstabilityTblEntry{16, 7, 4 };
  diskInstabilityTbl[14] = diskInstabilityTblEntry{17, 7, 4 };
  diskInstabilityTbl[15] = diskInstabilityTblEntry{18, 7, 4 };

  uint32_t roll = D6(m_gen) + D6(m_gen) + D6(m_gen);
  roll += m_diskMassModifier;

  if (roll >= 12)
  {
    uint32_t roll1 = D6(m_gen) + D6(m_gen) + D6(m_gen) + m_diskMassModifier;
    if (roll1 < 3) roll1 = 3; if (roll1 > 18) roll1 = 18;
    uint32_t roll2 = D6(m_gen) + D6(m_gen) + D6(m_gen) + m_diskMassModifier;
    if (roll2 < 3) roll2 = 3; if(roll2 > 18) roll2 = 18;

    uint32_t firstOrbit, cntPlanets;

    for (auto e : diskInstabilityTbl)                  // where do the instabilites start
    {
      if (roll1 == std::get<0>(e)) { firstOrbit = std::get<1>(e); break;}
    }

    for (auto e : diskInstabilityTbl)                  // number of planets
    {
      if (roll2 == std::get<0>(e)) { cntPlanets = std::get<2>(e); break; }
    }

    if (m_tblOrbits->item(firstOrbit, 1)->text().toDouble() > m_forbiddenZone)
    {
      uint32_t lastOrbit = firstOrbit + cntPlanets;
      for(uint32_t row = firstOrbit; row < lastOrbit; row++ )
      {
        m_tblOrbits->setItem(row, 2, new QTableWidgetItem(QString("disk instability planet")));
        if (row + 1 >= 17) break;
      }
    }
  }

  // step 11 - core accretion
  if ((m_formationIceLine > m_forbiddenZone) && (m_planetesimalMass >= 0.11))
  {
    uint32_t cntCoreAccretionPlanets;

    typedef std::tuple<int, int> coreAccretionTblEntry;
    std::array<coreAccretionTblEntry, 16> coreAccretionTlb;
    coreAccretionTlb[0] = coreAccretionTblEntry{ 3, -2 };
    coreAccretionTlb[1] = coreAccretionTblEntry{ 4, -2 };
    coreAccretionTlb[2] = coreAccretionTblEntry{ 5, -2 };
    coreAccretionTlb[3] = coreAccretionTblEntry{ 6, -1 };
    coreAccretionTlb[4] = coreAccretionTblEntry{ 7, -1 };
    coreAccretionTlb[5] = coreAccretionTblEntry{ 8, -1 };
    coreAccretionTlb[6] = coreAccretionTblEntry{ 9, 0 };
    coreAccretionTlb[7] = coreAccretionTblEntry{10, 0 };
    coreAccretionTlb[8] = coreAccretionTblEntry{11, 0 };
    coreAccretionTlb[9] = coreAccretionTblEntry{12, 0 };
    coreAccretionTlb[10] = coreAccretionTblEntry{13, 1 };
    coreAccretionTlb[11] = coreAccretionTblEntry{14, 1 };
    coreAccretionTlb[12] = coreAccretionTblEntry{15, 1 };
    coreAccretionTlb[13] = coreAccretionTblEntry{16, 2 };
    coreAccretionTlb[14] = coreAccretionTblEntry{17, 2 };
    coreAccretionTlb[15] = coreAccretionTblEntry{18, 2 };

    typedef std::tuple<int, int, double_t> migrationTblEntry;
    std::array<migrationTblEntry, 16> migrationTbl;
    migrationTbl[0] =  migrationTblEntry{ 3, 6, 1.0 };
    migrationTbl[1] =  migrationTblEntry{ 4, 6, 1.0 };
    migrationTbl[2] =  migrationTblEntry{ 5, 6, 1.0 };
    migrationTbl[3] =  migrationTblEntry{ 6, 6, 1.0 };
    migrationTbl[4] =  migrationTblEntry{ 7, 6, 1.0 };
    migrationTbl[5] =  migrationTblEntry{ 8, 6, 1.0 };
    migrationTbl[6] =  migrationTblEntry{ 9, 5, 0.75 };
    migrationTbl[7] =  migrationTblEntry{10, 5, 0.75 };
    migrationTbl[8] =  migrationTblEntry{11, 5, 0.75 };
    migrationTbl[9] =  migrationTblEntry{12, 4, 0.50 };
    migrationTbl[10] = migrationTblEntry{13, 4, 0.50 };
    migrationTbl[11] = migrationTblEntry{14, 3, 0.25 };
    migrationTbl[12] = migrationTblEntry{15, 2, 0.25 };
    migrationTbl[13] = migrationTblEntry{16, 1, 0.25 };
    migrationTbl[14] = migrationTblEntry{17, 0, 0.25 };
    migrationTbl[15] = migrationTblEntry{18, 0, 0.25 };

    uint32_t estPlanets1 = 20;                                   // large-enough number representing nay number
    if ((m_planetesimalMass >= 0.11) && (0.17 < m_planetesimalMass)) estPlanets1 = 1.0;
    if ((m_planetesimalMass >= 0.17) && (0.24 < m_planetesimalMass)) estPlanets1 = 2.0;
    CLogger::getInstance()->outMsg(cmdLine, CLogger::level::DEBUG, "estimate 1 for core accretion: %d", estPlanets1);
    
    // starting at orbit 6, count outward till (1) occupied by disk-instability planet, (2) outside slow-accretion line, or (3) forbidden zone
    uint32_t estPlanets2 = 0;
    for (uint32_t row = 6; row < 16; row++)
    {
      double_t radius = m_tblOrbits->item(row, 1)->text().toDouble();

      if (radius > m_slowAccretionLine) break;
      if (radius < m_forbiddenZone) break;
      if (m_tblOrbits->item(row, 2) != nullptr)
      {
        if (m_tblOrbits->item(row, 2)->text() == "disk instability planet") break;
      }


      estPlanets2++;
    }

    uint32_t roll = D6(m_gen) + D6(m_gen) + D6(m_gen);
    
    for (auto e : coreAccretionTlb)
    {
      if (roll == std::get<0>(e))
      {
        estPlanets2 += std::get<1>(e);
        break;
      }
    }
      
    CLogger::getInstance()->outMsg(cmdLine, CLogger::level::DEBUG, "estimate 2 for core accretion: %d", estPlanets2);
    cntCoreAccretionPlanets = std::min(estPlanets1, estPlanets2);
    
    // figure out where migrating planet winds up at....
    uint32_t finalOrbit;
    double_t planetesimalMassFactor;
    roll = D6(m_gen) + D6(m_gen) + D6(m_gen) + m_diskMassModifier;
    if (roll < 3) roll = 3; if (roll > 18) roll = 18;
    for (auto e : migrationTbl)
    {
      if (roll == std::get<0>(e))
      {
        finalOrbit = std::get<1>(e);
        planetesimalMassFactor = std::get<2>(e);
      }
    }

    for (uint32_t row = finalOrbit; row <= 5; row++)
    {
      m_tblOrbits->setItem(row, 3, new QTableWidgetItem(QString("depleted")));
    }

    // check for grand tack migration
    if (cntCoreAccretionPlanets >= 2)             // need at least two migrating planets
    {
      roll = D6(m_gen) + D6(m_gen) + D6(m_gen);
      if (roll >= 12)                              // grand tack takes place
      {
        roll = D6(m_gen) + D6(m_gen) + D6(m_gen);
        if (roll <= 8)
        {
          finalOrbit += 1; 
          if (finalOrbit >= 7) finalOrbit = 6;
        }
        if ((8 < roll) && (roll <= 16))
        {
          finalOrbit += 2;
          // need to check for inner-most disk instability or forbidden-zone
        }
        if ((16 < roll))
        {
          finalOrbit += 3;
          // need to check for inner-most disk instability or forbidden-zone
        }
      }
    }

    // place core-accretion planets
    uint32_t cntPlanetsAdded = 0;
    int32_t row = finalOrbit;
    do
    {
      if (m_tblOrbits->item(row, 3) != nullptr)
      {
        // check for early exit conditions....
        if (m_tblOrbits->item(row, 3)->text() == "invalid - outside slow accretion line") break;
        if (m_tblOrbits->item(row, 3)->text() == "invalid - in forbidden-zone") break;
      }
      
      m_tblOrbits->setItem(row, 2, new QTableWidgetItem(QString("core accretion planet")));
      row++;
      cntPlanetsAdded++;
    } while (cntPlanetsAdded < cntCoreAccretionPlanets);
  }

  // step 12 - Oligarchic collisions
  typedef std::tuple<int, int> oligarchicTblEntry;
  std::array<oligarchicTblEntry, 16> oligarchicTbl;
  oligarchicTbl[0] =  oligarchicTblEntry{ 3, -2 };
  oligarchicTbl[1] =  oligarchicTblEntry{ 4, -2 };
  oligarchicTbl[2] =  oligarchicTblEntry{ 5, -2 };
  oligarchicTbl[3] =  oligarchicTblEntry{ 6, -1 };
  oligarchicTbl[4] =  oligarchicTblEntry{ 7, -1 };
  oligarchicTbl[5] =  oligarchicTblEntry{ 8, -1 };
  oligarchicTbl[6] =  oligarchicTblEntry{ 9, 0 };
  oligarchicTbl[7] =  oligarchicTblEntry{10, 0 };
  oligarchicTbl[8] =  oligarchicTblEntry{11, 0 };
  oligarchicTbl[9] =  oligarchicTblEntry{12, 0 };
  oligarchicTbl[10] = oligarchicTblEntry{13, 1 };
  oligarchicTbl[11] = oligarchicTblEntry{14, 1 };
  oligarchicTbl[12] = oligarchicTblEntry{15, 1 };
  oligarchicTbl[13] = oligarchicTblEntry{16, 2 };
  oligarchicTbl[14] = oligarchicTblEntry{17, 2 };
  oligarchicTbl[15] = oligarchicTblEntry{18, 2 };

  // 12a - check orbit 0 & 1 is occupied by core accretion -> step 13
  bool doOligarchicGrowth1 = true;
  bool doOligarchicGrowth2 = true;
  if (m_tblOrbits->item(0, 2) != nullptr) if (m_tblOrbits->item(0, 2)->text() == "core accretion planet") doOligarchicGrowth1 &= false;
  if (m_tblOrbits->item(1, 2) != nullptr) if (m_tblOrbits->item(1, 2)->text() == "core accretion planet") doOligarchicGrowth2 &= false;
  
  // 12b - check orbit 1 & 1 is in forbidden zone -> step 13
  if (m_tblOrbits->item(0, 3) != nullptr) if (m_tblOrbits->item(0, 3)->text() == "invalid - in forbidden-zone") doOligarchicGrowth1 &= false;
  if (m_tblOrbits->item(1, 3) != nullptr) if (m_tblOrbits->item(1, 3)->text() == "invalid - in forbidden-zone") doOligarchicGrowth2 &= false;

  if (doOligarchicGrowth1 && doOligarchicGrowth2)
  {
    // 12c - count number of orbits from 1 to 5 that is not occupied by core accretion or forbidden zone (potential oligarchic planets)
    uint32_t cntOligarchicPlanets = 0;
    for (int32_t row = 1; row < 6; row++)
    {
      
      if (m_tblOrbits->item(row, 2) != nullptr)
      {
        if (m_tblOrbits->item(row, 2)->text() == "core accretion planet") break;
      }

      if (m_tblOrbits->item(row, 3) != nullptr)
      {
        if (m_tblOrbits->item(row, 3)->text() == "invalid - in forbidden-zone") break;
      }

      cntOligarchicPlanets++;
    }

    uint32_t roll = D6(m_gen) + D6(m_gen) + D6(m_gen);
    for (auto e : oligarchicTbl)
    {
      if (roll == std::get<0>(e))
      {
        cntOligarchicPlanets += std::get<1>(e);
        break;
      }
    }

    if (cntOligarchicPlanets < 0) cntOligarchicPlanets = 0;
    uint32_t startOrbit = 1;
    if (roll >= 13) startOrbit = 0;
    if (cntOligarchicPlanets > 0)
    {
      uint32_t addedOligarchicPlanets = 0;
      for (int32_t row = startOrbit; row < 6; row++)
      {
        if (addedOligarchicPlanets >= cntOligarchicPlanets) break;
        if (m_tblOrbits->item(row, 2) != nullptr) { if (m_tblOrbits->item(row, 2)->text() == "core accretion planet") break; }
        if (m_tblOrbits->item(row, 3) != nullptr) { if (m_tblOrbits->item(row, 3)->text() == "invalid - in forbidden zone") break; }

        m_tblOrbits->setItem(row, 2, new QTableWidgetItem(QString("Oligarchic collision planet")));
        addedOligarchicPlanets++;
      }
    }
  }


  // step 13 - planetary orbital radii
}
