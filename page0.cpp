#include "page0.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QGroupBox>

#include <QCheckBox>



page0::page0(QWidget* p) : QWidget(p)
{
  setupUI();
}

page0::~page0()
{

}


void page0::setupUI()
{
  // layout for overall page......
  QVBoxLayout* mainLayout = new QVBoxLayout(this);

  // layout for mass determination...
  QGroupBox* gbGlobalOpts = new QGroupBox(QString("Global Options"));
  QGridLayout* grid1 = new QGridLayout;

  m_chkAllowManual = new QCheckBox("Allow manual entry/modification of results");
  m_chkEarthLike = new QCheckBox("Generate Earth-like system");

  grid1->addWidget(m_chkAllowManual, 0, 0);
  grid1->addWidget(m_chkEarthLike, 1, 0);
  gbGlobalOpts->setLayout(grid1);

  QSpacerItem* spacer = new QSpacerItem(130, 130,QSizePolicy::Minimum,QSizePolicy::Expanding);

  mainLayout->addWidget(gbGlobalOpts);
  mainLayout->addSpacerItem(spacer);

  connect(m_chkEarthLike, &QCheckBox::toggled, this, &page0::onChkEarthLikeToggled);
  connect(m_chkAllowManual, &QCheckBox::toggled, this, &page0::onChkManualEntryToggled);
}


void page0::onApply()
{
  fprintf(stderr, "in function %s\n", __FUNCTION__);
  m_props.earthLike = m_chkEarthLike->isChecked();
  m_props.allowManual = m_chkAllowManual->isChecked();
  m_bDirty = false;
}


void page0::onInitData()
{
  m_chkEarthLike->setCheckState((m_props.earthLike ? Qt::Checked : Qt::Unchecked));
  m_chkAllowManual->setCheckState((m_props.allowManual ? Qt::Checked : Qt::Unchecked));
}

void page0::onChkEarthLikeToggled()
{ 
  m_bDirty = true;
}

void page0::onChkManualEntryToggled()
{
  m_bDirty = true;
}

