import React, { useEffect, useState } from "react";
import axios from "axios";
import styles from "../styles/Ambientes.module.css"; // se quiser estilizar

interface Environment {
    detected_people: string[];
    temperature: number;
    humidity: number;
}

export function Ambientes() {
    const [environment, setEnvironment] = useState<Environment | null>(null);
    const [loading, setLoading] = useState(true);

    useEffect(() => {
        async function fetchEnvironment() {
            try {
                const response = await axios.get("http://127.0.0.1:8000/environment/");
                setEnvironment(response.data);
            } catch (error) {
                console.error("Erro ao buscar dados do ambiente:", error);
            } finally {
                setLoading(false);
            }
        }

        fetchEnvironment();
        const interval = setInterval(fetchEnvironment, 5000); // atualiza a cada 5s
        return () => clearInterval(interval);
    }, []);

    if (loading) return <p>Carregando...</p>;

    if (!environment) return <p>Nenhum dado disponível</p>;

    return (
        <div className={styles.ambientes}>
            <h1>Monitoramento do Ambiente 🌎</h1>

            <div className={styles.infoBox}>
                <h2>Pessoas detectadas:</h2>
                {environment.detected_people.length > 0 ? (
                    <ul>
                        {environment.detected_people.map((person, index) => (
                            <li key={index}>{person}</li>
                        ))}
                    </ul>
                ) : (
                    <p>Nenhuma pessoa detectada</p>
                )}
            </div>

            <div className={styles.infoBox}>
                <h2>Quantidade de pessoas:</h2>
                <p>{environment.detected_people.length}</p>
            </div>

            <div className={styles.infoBox}>
                <h2>Temperatura:</h2>
                <p>{environment.temperature.toFixed(1)} °C</p>
            </div>

            <div className={styles.infoBox}>
                <h2>Umidade:</h2>
                <p>{environment.humidity.toFixed(1)} %</p>
            </div>
        </div>
    );
}
