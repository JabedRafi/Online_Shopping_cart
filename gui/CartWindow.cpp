#include "CartWindow.h"

#include "FileManager.h"
#include "ui_CartWindow.h"

#include <QDir>
#include <QAbstractItemView>
#include <QComboBox>
#include <QFileDialog>
#include <QHeaderView>
#include <QMessageBox>
#include <QTableWidgetItem>

#include <exception>
#include <memory>
#include <utility>

namespace {
QString money(double amount) {
    return QString("$%1").arg(amount, 0, 'f', 2);
}

std::unique_ptr<Customization> selectedCustomization(int option, const QString& engraving) {
    if (option == 1) {
        return std::make_unique<GiftWrap>();
    }
    if (option == 2) {
        // Engraving validates its length in the model before cart data changes.
        return std::make_unique<Engraving>(engraving.trimmed().toStdString());
    }
    return nullptr;
}
}

CartWindow::CartWindow(QWidget* parent)
    : QMainWindow(parent), ui_(std::make_unique<Ui::CartWindow>()) {
    ui_->setupUi(this);

    // Store each product ID as item data so display text can stay user friendly.
    for (const auto& product : catalog_.products()) {
        ui_->productCombo->addItem(
            QString("%1  ·  %2")
                .arg(QString::fromStdString(product->name()), money(product->unitPrice())),
            QString::fromStdString(product->id()));
    }

    ui_->cartTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    ui_->cartTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    ui_->cartTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    ui_->cartTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
    ui_->cartTable->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    ui_->cartTable->verticalHeader()->setVisible(false);
    ui_->cartTable->setSelectionMode(QAbstractItemView::SingleSelection);
    ui_->engravingEdit->setEnabled(false);

    connect(ui_->addButton, &QPushButton::clicked, this, &CartWindow::addSelected);
    connect(ui_->updateButton, &QPushButton::clicked, this, &CartWindow::updateSelected);
    connect(ui_->removeButton, &QPushButton::clicked, this, &CartWindow::removeSelected);
    connect(ui_->saveButton, &QPushButton::clicked, this, &CartWindow::saveCart);
    connect(ui_->loadButton, &QPushButton::clicked, this, &CartWindow::loadCart);
    connect(ui_->customCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            ui_->engravingEdit, [this](int option) {
                ui_->engravingEdit->setEnabled(option == 2);
                ui_->engravingEdit->setPlaceholderText(
                    option == 2 ? "Engraving text (1–30 characters)"
                                : "Choose Engraving above to enter text");
            });
    connect(ui_->cartTable, &QTableWidget::itemSelectionChanged,
            this, &CartWindow::selectionChanged);

    updateSummary();
}

CartWindow::~CartWindow() = default;

void CartWindow::addSelected() {
    try {
        const auto id = ui_->productCombo->currentData().toString().toStdString();
        const auto& product = catalog_.find(id);
        auto customization = selectedCustomization(
            ui_->customCombo->currentIndex(), ui_->engravingEdit->text());

        cart_.add(id, product.name(), product.unitPrice(), ui_->quantitySpin->value());
        if (customization) {
            cart_.customize(id, std::move(customization));
        }

        updateSummary();
        ui_->statusLabel->setText(QString("Added %1 to your cart.")
                                      .arg(QString::fromStdString(product.name())));
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Could not add item", error.what());
    }
}

void CartWindow::updateSelected() {
    const int row = ui_->cartTable->currentRow();
    if (row < 0 || row >= static_cast<int>(cart_.items().size())) {
        ui_->statusLabel->setText("Select an item in the cart before updating it.");
        return;
    }

    const auto id = cart_.items()[row].productId();
    try {
        // Build and validate customization first so invalid engraving cannot
        // leave the quantity changed while the customization stays old.
        auto customization = selectedCustomization(
            ui_->customCombo->currentIndex(), ui_->engravingEdit->text());
        cart_.setQuantity(id, ui_->quantitySpin->value());
        cart_.customize(id, std::move(customization));

        ui_->statusLabel->setText("Cart item updated.");
        updateSummary();
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Could not update item", error.what());
    }
}

void CartWindow::removeSelected() {
    const int row = ui_->cartTable->currentRow();
    if (row < 0 || row >= static_cast<int>(cart_.items().size())) {
        ui_->statusLabel->setText("Select an item in the cart before removing it.");
        return;
    }

    const QString name = QString::fromStdString(cart_.items()[row].name());
    QMessageBox confirmation(this);
    confirmation.setIcon(QMessageBox::Question);
    confirmation.setWindowTitle("Remove item");
    confirmation.setText(QString("Remove %1 from your cart?").arg(name));
    confirmation.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
    confirmation.setDefaultButton(QMessageBox::No);
    confirmation.setStyleSheet(
        "QMessageBox { background: #ffffff; color: #17231f; }"
        "QMessageBox QLabel { color: #17231f; min-width: 240px; }"
        "QMessageBox QPushButton { color: #244238; background: #edf3ef; border: 0; "
        "border-radius: 7px; padding: 8px 18px; }");
    if (confirmation.exec() != QMessageBox::Yes) {
        return;
    }

    cart_.remove(cart_.items()[row].productId());
    updateSummary();
    ui_->statusLabel->setText(QString("Removed %1 from your cart.").arg(name));
}

void CartWindow::saveCart() {
    const QString path = QFileDialog::getSaveFileName(
        this, "Save shopping cart", QDir::current().filePath("data/cart.txt"), "Cart files (*.txt)");
    if (path.isEmpty()) {
        return;
    }

    try {
        FileManager::save(cart_, path.toStdString());
        ui_->statusLabel->setText("Cart saved successfully.");
    } catch (const std::exception& error) {
        QMessageBox::critical(this, "Could not save cart", error.what());
    }
}

void CartWindow::loadCart() {
    const QString path = QFileDialog::getOpenFileName(
        this, "Load shopping cart", QDir::current().filePath("data"), "Cart files (*.txt)");
    if (path.isEmpty()) {
        return;
    }

    try {
        FileManager::load(cart_, path.toStdString());
        updateSummary();
        ui_->statusLabel->setText("Cart loaded successfully.");
    } catch (const std::exception& error) {
        QMessageBox::critical(this, "Could not load cart", error.what());
    }
}

void CartWindow::selectionChanged() {
    const int row = ui_->cartTable->currentRow();
    if (row < 0 || row >= static_cast<int>(cart_.items().size())) {
        return;
    }

    const auto& item = cart_.items()[row];
    ui_->quantitySpin->setValue(item.quantity());
    ui_->customCombo->setCurrentIndex(0);
    ui_->engravingEdit->clear();

    if (item.customization()) {
        const QString description = QString::fromStdString(item.customization()->description());
        if (description == "Gift wrap") {
            ui_->customCombo->setCurrentIndex(1);
        } else if (description.startsWith("Engraving: ")) {
            ui_->customCombo->setCurrentIndex(2);
            ui_->engravingEdit->setText(description.mid(QString("Engraving: ").size()));
        }
    }
    ui_->statusLabel->setText(QString("Editing %1. Change the quantity or personalization above.")
                                  .arg(QString::fromStdString(item.name())));
}

void CartWindow::updateSummary() {
    ui_->cartTable->setRowCount(static_cast<int>(cart_.items().size()));

    for (int row = 0; row < static_cast<int>(cart_.items().size()); ++row) {
        const auto& item = cart_.items()[row];
        auto* productName = new QTableWidgetItem(QString::fromStdString(item.name()));
        productName->setData(Qt::UserRole, QString::fromStdString(item.productId()));
        ui_->cartTable->setItem(row, 0, productName);
        ui_->cartTable->setItem(row, 1, new QTableWidgetItem(money(item.unitPrice())));
        ui_->cartTable->setItem(row, 2, new QTableWidgetItem(QString::number(item.quantity())));
        ui_->cartTable->setItem(row, 3, new QTableWidgetItem(
            item.customization() ? QString::fromStdString(item.customization()->description()) : "None"));
        ui_->cartTable->setItem(row, 4, new QTableWidgetItem(money(item.lineTotal())));
    }

    ui_->summaryLabel->setText(QString("Subtotal: %1").arg(money(cart_.subtotal())));
    if (cart_.items().empty()) {
        ui_->statusLabel->setText("Your cart is empty. Add an item to get started.");
    } else {
        ui_->statusLabel->setText(QString("%1 products  ·  %2 total units")
                                      .arg(cart_.distinctProducts())
                                      .arg(cart_.totalUnits()));
    }
}

