import styles from '../styles/Footer.module.css'; 

export function Footer(){
    return(
        <footer className={styles.footerComponent}>
            © {new Date().getFullYear()} | GIRA Produced By Giovana Cristina & Israel Santana.
        </footer>
    )
}