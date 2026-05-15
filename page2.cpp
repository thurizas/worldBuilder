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
  qsHeaders << "nbr" << "radius" << "notes";
  m_tblOrbits = new QTableWidget;
  m_tblOrbits->setColumnCount(qsHeaders.size());
  m_tblOrbits->setRowCount(17);
  m_tblOrbits->setHorizontalHeaderLabels(qsHeaders);


  grid2->addWidget(m_tblOrbits, 0, 0, 1, 3);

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

}
