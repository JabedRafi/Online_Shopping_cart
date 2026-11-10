#pragma once
#include "Catalog.h"
#include "ShoppingCart.h"
#include <QMainWindow>
#include <memory>

namespace Ui { class CartWindow; }

class CartWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit CartWindow(QWidget* parent = nullptr);
    ~CartWindow() override;

private slots:
    void addSelected();
    void updateSelected();
    void removeSelected();
    void saveCart();
    void loadCart();
    void selectionChanged();
    void updateSummary();

private:
    std::unique_ptr<Ui::CartWindow> ui_;
    Catalog catalog_;
    ShoppingCart cart_;
};


