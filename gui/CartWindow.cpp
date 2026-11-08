#include "CartWindow.h"
#include "FileManager.h"
#include "ui_CartWindow.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QFileDialog>
#include <QTableWidgetItem>
#include <QDir>
#include <iomanip>
#include <sstream>
CartWindow::CartWindow(QWidget* parent):QMainWindow(parent),ui_(std::make_unique<Ui::CartWindow>()){ui_->setupUi(this);for(const auto&p:catalog_.products())ui_->productCombo->addItem(QString::fromStdString(p->name()+" — $"+std::to_string(p->unitPrice())),QString::fromStdString(p->id()));connect(ui_->addButton,&QPushButton::clicked,this,&CartWindow::addSelected);connect(ui_->updateButton,&QPushButton::clicked,this,&CartWindow::updateSelected);connect(ui_->removeButton,&QPushButton::clicked,this,&CartWindow::removeSelected);connect(ui_->saveButton,&QPushButton::clicked,this,&CartWindow::saveCart);connect(ui_->loadButton,&QPushButton::clicked,this,&CartWindow::loadCart);updateSummary();}
CartWindow::~CartWindow()=default;
void CartWindow::addSelected(){try{const auto id=ui_->productCombo->currentData().toString().toStdString();const auto&p=catalog_.find(id);cart_.add(id,p.name(),p.unitPrice(),ui_->quantitySpin->value());updateSummary();}catch(const std::exception&e){QMessageBox::warning(this,"Cannot add product",e.what());}}
void CartWindow::updateSelected(){int row=ui_->cartTable->currentRow();if(row<0)return;auto id=ui_->cartTable->item(row,0)->data(Qt::UserRole).toString().toStdString();bool ok=false;int q=QInputDialog::getInt(this,"Change quantity","Quantity",cart_.items()[row].quantity(),0,CartItem::MaxQuantity,1,&ok);if(!ok)return;try{if(q==0){if(QMessageBox::question(this,"Remove item?","A quantity of zero removes this product. Continue?")==QMessageBox::Yes)cart_.remove(id);else return;}else{std::unique_ptr<Customization> candidate;int c=ui_->customCombo->currentIndex();if(c==1)candidate=std::make_unique<GiftWrap>();else if(c==2)candidate=std::make_unique<Engraving>(ui_->engravingEdit->text().toStdString());cart_.setQuantity(id,q);cart_.customize(id,std::move(candidate));}updateSummary();}catch(const std::exception&e){QMessageBox::warning(this,"Invalid change",e.what());}}
void CartWindow::removeSelected(){int row=ui_->cartTable->currentRow();if(row>=0){cart_.remove(ui_->cartTable->item(row,0)->data(Qt::UserRole).toString().toStdString());updateSummary();}}
void CartWindow::saveCart(){QString path=QFileDialog::getSaveFileName(this,"Save cart",QDir::current().filePath("data/cart.txt"),"Cart files (*.txt)");if(path.isEmpty())return;try{FileManager::save(cart_,path.toStdString());}catch(const std::exception&e){QMessageBox::critical(this,"Save failed",e.what());}}
void CartWindow::loadCart(){QString path=QFileDialog::getOpenFileName(this,"Load cart",QDir::current().filePath("data"),"Cart files (*.txt)");if(path.isEmpty())return;try{FileManager::load(cart_,path.toStdString());updateSummary();}catch(const std::exception&e){QMessageBox::critical(this,"Load failed",e.what());}}
void CartWindow::updateSummary(){ui_->cartTable->setRowCount(static_cast<int>(cart_.items().size()));for(int r=0;r<static_cast<int>(cart_.items().size());++r){const auto&i=cart_.items()[r];auto name=new QTableWidgetItem(QString::fromStdString(i.name()));name->setData(Qt::UserRole,QString::fromStdString(i.productId()));ui_->cartTable->setItem(r,0,name);ui_->cartTable->setItem(r,1,new QTableWidgetItem(QString("$%1").arg(i.unitPrice(),0,'f',2)));ui_->cartTable->setItem(r,2,new QTableWidgetItem(QString::number(i.quantity())));ui_->cartTable->setItem(r,3,new QTableWidgetItem(i.customization()?QString::fromStdString(i.customization()->description()):"None"));ui_->cartTable->setItem(r,4,new QTableWidgetItem(QString("$%1").arg(i.lineTotal(),0,'f',2)));}ui_->summaryLabel->setText(cart_.items().empty()?"Cart is empty. Subtotal: $0.00":QString("%1 distinct products · %2 total units · Subtotal: $%3").arg(cart_.distinctProducts()).arg(cart_.totalUnits()).arg(cart_.subtotal(),0,'f',2));}


