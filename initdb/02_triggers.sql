-- Funktion für den Trigger
CREATE OR REPLACE FUNCTION update_stock_amount()
RETURNS TRIGGER AS $$
BEGIN
    -- Aktualisiere stock_amount in materials
    UPDATE materials
    SET stock_amount = stock_amount + NEW.change_amount
    WHERE id = NEW.material_id;

    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

-- Trigger erstellen
CREATE TRIGGER update_material_stock
    AFTER INSERT ON stock_movements
    FOR EACH ROW
    EXECUTE FUNCTION update_stock_amount();

-- Optional: Trigger für Löschungen (falls benötigt)
CREATE OR REPLACE FUNCTION revert_stock_amount()
RETURNS TRIGGER AS $$
BEGIN
    UPDATE materials
    SET stock_amount = stock_amount - OLD.change_amount
    WHERE id = OLD.material_id;
    IF stock_amount < 0 THEN
        stock_amount := 0; END IF;

    RETURN OLD;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER revert_material_stock
    BEFORE DELETE ON stock_movements
    FOR EACH ROW
    EXECUTE FUNCTION revert_stock_amount();